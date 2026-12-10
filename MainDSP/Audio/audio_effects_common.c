/*
 * 实现效果算法共用的数值运算、缓冲区操作和信号处理函数。
 * Implements numerical routines, buffer operations and signal processing functions shared by effects.
 *
 * Quick-sort helpers adapted from Programiz: https://www.programiz.com/dsa/quick-sort
 */

#include "audio_effects_common.h"

int32_t const Gain_Table[DB_TABLE_LEN + 1] = {
    32768, 29193, 26008, 23170, 20643, 18390, 16384, 14596, 13004, 11585, 10321,
    9195,  8192,  7298,  6502,  5793,  5161,  4598,  4096,  3649,  3251,  2896,
    2580,  2299,  2048,  1825,  1625,  1448,  1290,  1149,  1024,  912,   813,
    724,   645,   575,   512,   456,   406,   362,   323,   287,   256,   228,
    203,   181,   161,   144,   128,   114,   102,   91,    81,    72,    64,
    57,    51,    45,    40,    36,    32,    29,    25,    23,    20,    18,
    16,    14,    13,    11,    10,    9,     8,     7,     6,     6,     5,
    4,     4,     4,     3,
};

int32_t const Sqrt_Gain_Table[DB_TABLE_LEN + 1] = {
    32768, 30929, 29193, 27554, 26008, 24548, 23170, 21870, 20643, 19484, 18390,
    17358, 16384, 15464, 14596, 13777, 13004, 12274, 11585, 10935, 10321, 9742,
    9195,  8679,  8192,  7732,  7298,  6889,  6502,  6137,  5793,  5468,  5161,
    4871,  4598,  4340,  4096,  3866,  3649,  3444,  3251,  3069,  2896,  2734,
    2580,  2435,  2299,  2170,  2048,  1933,  1825,  1722,  1625,  1534,  1448,
    1367,  1290,  1218,  1149,  1085,  1024,  967,   912,   861,   813,   767,
    724,   683,   645,   609,   575,   542,   512,   483,   456,   431,   406,
    384,   362,   342,   323,
};

float SA_GetCJJLibVersion(void) { return CJJLIB_VERSION; }

int32_t SA_DBGain(int32_t base, int32_t db) {
  if (base < 0x7fff && base > -0x7fff) {
    if (db > 0) {
      base = base * Gain_Table[42 - db] / 256;
    } else {
      base = base * Gain_Table[-db] / 32768;
    }
  } else {
    base = base / 128 * Gain_Table[48 - db];
  }
  return base;
}

int32_t SA_DBGain_Float(int32_t x, float db) {
  int32_t floor;
  int32_t val1, val2;
  if (db >= 0) {
    floor = (int32_t)db;
  } else {
    floor = (int32_t)db - 1;
  }
  val1 = SA_DBGain(x, floor);
  val2 = SA_DBGain(x, floor + 1);
  db = db - floor;
  return (int32_t)(val1 + (val2 - val1) * db);
}

void *SA_Malloc(int size) {
  if (size > 0) {
    return malloc((uint32_t)size);
  } else {
    return NULL;
  }
}

void SA_Free(void *buf) { free(buf); }

void SA_MemClear(int8_t *target, int32_t memlen) {
  if (memlen > 0) {
    memset((void *)target, 0, (uint32_t)memlen);
  }
}

static void SA_Memcpy(int8_t *target, int8_t *source, int32_t memlen) {
  if (memlen > 0) {
    memcpy((void *)target, (void *)source, (uint32_t)memlen);
  }
}

int32_t LookUpTable(int32_t const *table, int32_t tableXScale, int32_t x) {
  int32_t floor, dec;
  int32_t value;
  ZERO_PROTECT(tableXScale);
  floor = x / tableXScale;
  dec = x - floor * tableXScale;
  value = SA_Divide_Round(
      dec * table[floor + 1] + (tableXScale - dec) * table[floor], tableXScale);
  return value;
}

int32_t LookUpTable16(int16_t const *table, int32_t tableXScale, int32_t x) {
  int32_t floor, dec;
  int32_t value;
  ZERO_PROTECT(tableXScale);
  floor = x / tableXScale;
  dec = x - floor * tableXScale;
  value = SA_Divide_Round(dec * (int32_t)table[floor + 1] +
                              (tableXScale - dec) * (int32_t)table[floor],
                          tableXScale);
  return value;
}

static int32_t const Log1024[1025] = {
    0,    0,    710,  1125, 1420, 1648, 1835, 1993, 2129, 2250, 2358, 2455,
    2545, 2627, 2702, 2773, 2839, 2901, 2960, 3015, 3068, 3118, 3165, 3211,
    3254, 3296, 3336, 3375, 3412, 3448, 3483, 3516, 3549, 3580, 3611, 3641,
    3670, 3698, 3725, 3751, 3777, 3803, 3827, 3851, 3875, 3898, 3921, 3943,
    3964, 3985, 4006, 4026, 4046, 4066, 4085, 4104, 4122, 4140, 4158, 4175,
    4193, 4210, 4226, 4243, 4259, 4275, 4290, 4306, 4321, 4336, 4350, 4365,
    4379, 4393, 4407, 4421, 4435, 4448, 4461, 4474, 4487, 4500, 4512, 4525,
    4537, 4549, 4561, 4573, 4585, 4596, 4608, 4619, 4630, 4641, 4652, 4663,
    4674, 4685, 4695, 4705, 4716, 4726, 4736, 4746, 4756, 4766, 4775, 4785,
    4795, 4804, 4813, 4823, 4832, 4841, 4850, 4859, 4868, 4876, 4885, 4894,
    4902, 4911, 4919, 4928, 4936, 4944, 4952, 4960, 4968, 4976, 4984, 4992,
    5000, 5008, 5015, 5023, 5031, 5038, 5046, 5053, 5060, 5068, 5075, 5082,
    5089, 5096, 5103, 5110, 5117, 5124, 5131, 5138, 5144, 5151, 5158, 5164,
    5171, 5178, 5184, 5191, 5197, 5203, 5210, 5216, 5222, 5228, 5235, 5241,
    5247, 5253, 5259, 5265, 5271, 5277, 5283, 5289, 5295, 5300, 5306, 5312,
    5318, 5323, 5329, 5335, 5340, 5346, 5351, 5357, 5362, 5368, 5373, 5378,
    5384, 5389, 5394, 5400, 5405, 5410, 5415, 5420, 5425, 5431, 5436, 5441,
    5446, 5451, 5456, 5461, 5466, 5471, 5475, 5480, 5485, 5490, 5495, 5500,
    5504, 5509, 5514, 5518, 5523, 5528, 5532, 5537, 5542, 5546, 5551, 5555,
    5560, 5564, 5569, 5573, 5577, 5582, 5586, 5591, 5595, 5599, 5604, 5608,
    5612, 5616, 5621, 5625, 5629, 5633, 5637, 5642, 5646, 5650, 5654, 5658,
    5662, 5666, 5670, 5674, 5678, 5682, 5686, 5690, 5694, 5698, 5702, 5706,
    5710, 5714, 5718, 5721, 5725, 5729, 5733, 5737, 5740, 5744, 5748, 5752,
    5755, 5759, 5763, 5766, 5770, 5774, 5777, 5781, 5785, 5788, 5792, 5795,
    5799, 5802, 5806, 5809, 5813, 5816, 5820, 5823, 5827, 5830, 5834, 5837,
    5841, 5844, 5847, 5851, 5854, 5858, 5861, 5864, 5868, 5871, 5874, 5878,
    5881, 5884, 5887, 5891, 5894, 5897, 5900, 5904, 5907, 5910, 5913, 5916,
    5919, 5923, 5926, 5929, 5932, 5935, 5938, 5941, 5944, 5948, 5951, 5954,
    5957, 5960, 5963, 5966, 5969, 5972, 5975, 5978, 5981, 5984, 5987, 5990,
    5993, 5996, 5999, 6001, 6004, 6007, 6010, 6013, 6016, 6019, 6022, 6025,
    6027, 6030, 6033, 6036, 6039, 6041, 6044, 6047, 6050, 6053, 6055, 6058,
    6061, 6064, 6066, 6069, 6072, 6075, 6077, 6080, 6083, 6085, 6088, 6091,
    6093, 6096, 6099, 6101, 6104, 6107, 6109, 6112, 6115, 6117, 6120, 6122,
    6125, 6128, 6130, 6133, 6135, 6138, 6140, 6143, 6145, 6148, 6151, 6153,
    6156, 6158, 6161, 6163, 6166, 6168, 6170, 6173, 6175, 6178, 6180, 6183,
    6185, 6188, 6190, 6193, 6195, 6197, 6200, 6202, 6205, 6207, 6209, 6212,
    6214, 6216, 6219, 6221, 6224, 6226, 6228, 6231, 6233, 6235, 6238, 6240,
    6242, 6244, 6247, 6249, 6251, 6254, 6256, 6258, 6260, 6263, 6265, 6267,
    6269, 6272, 6274, 6276, 6278, 6281, 6283, 6285, 6287, 6289, 6292, 6294,
    6296, 6298, 6300, 6303, 6305, 6307, 6309, 6311, 6313, 6316, 6318, 6320,
    6322, 6324, 6326, 6328, 6330, 6333, 6335, 6337, 6339, 6341, 6343, 6345,
    6347, 6349, 6351, 6353, 6356, 6358, 6360, 6362, 6364, 6366, 6368, 6370,
    6372, 6374, 6376, 6378, 6380, 6382, 6384, 6386, 6388, 6390, 6392, 6394,
    6396, 6398, 6400, 6402, 6404, 6406, 6408, 6410, 6412, 6414, 6416, 6418,
    6420, 6421, 6423, 6425, 6427, 6429, 6431, 6433, 6435, 6437, 6439, 6441,
    6443, 6444, 6446, 6448, 6450, 6452, 6454, 6456, 6458, 6459, 6461, 6463,
    6465, 6467, 6469, 6471, 6472, 6474, 6476, 6478, 6480, 6482, 6483, 6485,
    6487, 6489, 6491, 6493, 6494, 6496, 6498, 6500, 6502, 6503, 6505, 6507,
    6509, 6510, 6512, 6514, 6516, 6518, 6519, 6521, 6523, 6525, 6526, 6528,
    6530, 6532, 6533, 6535, 6537, 6538, 6540, 6542, 6544, 6545, 6547, 6549,
    6550, 6552, 6554, 6556, 6557, 6559, 6561, 6562, 6564, 6566, 6567, 6569,
    6571, 6572, 6574, 6576, 6577, 6579, 6581, 6582, 6584, 6586, 6587, 6589,
    6591, 6592, 6594, 6596, 6597, 6599, 6600, 6602, 6604, 6605, 6607, 6609,
    6610, 6612, 6613, 6615, 6617, 6618, 6620, 6621, 6623, 6625, 6626, 6628,
    6629, 6631, 6632, 6634, 6636, 6637, 6639, 6640, 6642, 6643, 6645, 6647,
    6648, 6650, 6651, 6653, 6654, 6656, 6657, 6659, 6660, 6662, 6663, 6665,
    6667, 6668, 6670, 6671, 6673, 6674, 6676, 6677, 6679, 6680, 6682, 6683,
    6685, 6686, 6688, 6689, 6691, 6692, 6694, 6695, 6697, 6698, 6699, 6701,
    6702, 6704, 6705, 6707, 6708, 6710, 6711, 6713, 6714, 6716, 6717, 6718,
    6720, 6721, 6723, 6724, 6726, 6727, 6729, 6730, 6731, 6733, 6734, 6736,
    6737, 6739, 6740, 6741, 6743, 6744, 6746, 6747, 6748, 6750, 6751, 6753,
    6754, 6755, 6757, 6758, 6760, 6761, 6762, 6764, 6765, 6767, 6768, 6769,
    6771, 6772, 6773, 6775, 6776, 6778, 6779, 6780, 6782, 6783, 6784, 6786,
    6787, 6788, 6790, 6791, 6793, 6794, 6795, 6797, 6798, 6799, 6801, 6802,
    6803, 6805, 6806, 6807, 6809, 6810, 6811, 6813, 6814, 6815, 6816, 6818,
    6819, 6820, 6822, 6823, 6824, 6826, 6827, 6828, 6830, 6831, 6832, 6833,
    6835, 6836, 6837, 6839, 6840, 6841, 6842, 6844, 6845, 6846, 6848, 6849,
    6850, 6851, 6853, 6854, 6855, 6856, 6858, 6859, 6860, 6862, 6863, 6864,
    6865, 6867, 6868, 6869, 6870, 6872, 6873, 6874, 6875, 6877, 6878, 6879,
    6880, 6882, 6883, 6884, 6885, 6886, 6888, 6889, 6890, 6891, 6893, 6894,
    6895, 6896, 6897, 6899, 6900, 6901, 6902, 6904, 6905, 6906, 6907, 6908,
    6910, 6911, 6912, 6913, 6914, 6916, 6917, 6918, 6919, 6920, 6921, 6923,
    6924, 6925, 6926, 6927, 6929, 6930, 6931, 6932, 6933, 6934, 6936, 6937,
    6938, 6939, 6940, 6941, 6943, 6944, 6945, 6946, 6947, 6948, 6950, 6951,
    6952, 6953, 6954, 6955, 6957, 6958, 6959, 6960, 6961, 6962, 6963, 6965,
    6966, 6967, 6968, 6969, 6970, 6971, 6972, 6974, 6975, 6976, 6977, 6978,
    6979, 6980, 6981, 6983, 6984, 6985, 6986, 6987, 6988, 6989, 6990, 6991,
    6993, 6994, 6995, 6996, 6997, 6998, 6999, 7000, 7001, 7003, 7004, 7005,
    7006, 7007, 7008, 7009, 7010, 7011, 7012, 7013, 7015, 7016, 7017, 7018,
    7019, 7020, 7021, 7022, 7023, 7024, 7025, 7026, 7027, 7029, 7030, 7031,
    7032, 7033, 7034, 7035, 7036, 7037, 7038, 7039, 7040, 7041, 7042, 7043,
    7044, 7046, 7047, 7048, 7049, 7050, 7051, 7052, 7053, 7054, 7055, 7056,
    7057, 7058, 7059, 7060, 7061, 7062, 7063, 7064, 7065, 7066, 7067, 7068,
    7069, 7070, 7071, 7073, 7074, 7075, 7076, 7077, 7078, 7079, 7080, 7081,
    7082, 7083, 7084, 7085, 7086, 7087, 7088, 7089, 7090, 7091, 7092, 7093,
    7094, 7095, 7096, 7097, 7098};

static int32_t const LogAdjust[33] = {
    0,     710,   1420,  2129,  2839,  3549,  4259,  4968,  5678,  6388,  7098,
    7808,  8517,  9227,  9937,  10647, 11357, 12066, 12776, 13486, 14196, 14905,
    15615, 16325, 17035, 17745, 18454, 19164, 19874, 20584, 21293, 22003, 22713,
};

int32_t CjjLog(int32_t x) {
  int32_t logtimes;
  if (x < 1) {
    return -10000;
  }
  logtimes = 0;
  if (x > 1024) {
    while (x > 8192) {
      x = x >> 4;
      logtimes += 4;
    }
    while (x > 2048) {
      x = x >> 2;
      logtimes += 2;
    }
    while (x > 1024) {
      x = x >> 1;
      logtimes++;
    }
  }
  return Log1024[x] + LogAdjust[logtimes];
}

static int32_t const Exp1024[1025] = {
    1024, 1025, 1026, 1027, 1028, 1029, 1030, 1031, 1032, 1033, 1034, 1035,
    1036, 1037, 1038, 1039, 1040, 1041, 1042, 1043, 1044, 1045, 1046, 1047,
    1048, 1049, 1050, 1051, 1052, 1053, 1054, 1055, 1057, 1058, 1059, 1060,
    1061, 1062, 1063, 1064, 1065, 1066, 1067, 1068, 1069, 1070, 1071, 1072,
    1073, 1074, 1075, 1076, 1077, 1078, 1079, 1081, 1082, 1083, 1084, 1085,
    1086, 1087, 1088, 1089, 1090, 1091, 1092, 1093, 1094, 1095, 1096, 1098,
    1099, 1100, 1101, 1102, 1103, 1104, 1105, 1106, 1107, 1108, 1109, 1110,
    1112, 1113, 1114, 1115, 1116, 1117, 1118, 1119, 1120, 1121, 1122, 1124,
    1125, 1126, 1127, 1128, 1129, 1130, 1131, 1132, 1133, 1135, 1136, 1137,
    1138, 1139, 1140, 1141, 1142, 1143, 1145, 1146, 1147, 1148, 1149, 1150,
    1151, 1152, 1154, 1155, 1156, 1157, 1158, 1159, 1160, 1161, 1163, 1164,
    1165, 1166, 1167, 1168, 1169, 1171, 1172, 1173, 1174, 1175, 1176, 1177,
    1179, 1180, 1181, 1182, 1183, 1184, 1186, 1187, 1188, 1189, 1190, 1191,
    1193, 1194, 1195, 1196, 1197, 1198, 1200, 1201, 1202, 1203, 1204, 1205,
    1207, 1208, 1209, 1210, 1211, 1212, 1214, 1215, 1216, 1217, 1218, 1220,
    1221, 1222, 1223, 1224, 1226, 1227, 1228, 1229, 1230, 1232, 1233, 1234,
    1235, 1236, 1238, 1239, 1240, 1241, 1242, 1244, 1245, 1246, 1247, 1249,
    1250, 1251, 1252, 1253, 1255, 1256, 1257, 1258, 1260, 1261, 1262, 1263,
    1264, 1266, 1267, 1268, 1269, 1271, 1272, 1273, 1274, 1276, 1277, 1278,
    1279, 1281, 1282, 1283, 1284, 1286, 1287, 1288, 1289, 1291, 1292, 1293,
    1294, 1296, 1297, 1298, 1300, 1301, 1302, 1303, 1305, 1306, 1307, 1308,
    1310, 1311, 1312, 1314, 1315, 1316, 1317, 1319, 1320, 1321, 1323, 1324,
    1325, 1326, 1328, 1329, 1330, 1332, 1333, 1334, 1336, 1337, 1338, 1339,
    1341, 1342, 1343, 1345, 1346, 1347, 1349, 1350, 1351, 1353, 1354, 1355,
    1357, 1358, 1359, 1361, 1362, 1363, 1365, 1366, 1367, 1369, 1370, 1371,
    1373, 1374, 1375, 1377, 1378, 1379, 1381, 1382, 1383, 1385, 1386, 1387,
    1389, 1390, 1391, 1393, 1394, 1396, 1397, 1398, 1400, 1401, 1402, 1404,
    1405, 1406, 1408, 1409, 1411, 1412, 1413, 1415, 1416, 1418, 1419, 1420,
    1422, 1423, 1424, 1426, 1427, 1429, 1430, 1431, 1433, 1434, 1436, 1437,
    1438, 1440, 1441, 1443, 1444, 1445, 1447, 1448, 1450, 1451, 1453, 1454,
    1455, 1457, 1458, 1460, 1461, 1463, 1464, 1465, 1467, 1468, 1470, 1471,
    1473, 1474, 1475, 1477, 1478, 1480, 1481, 1483, 1484, 1486, 1487, 1488,
    1490, 1491, 1493, 1494, 1496, 1497, 1499, 1500, 1502, 1503, 1505, 1506,
    1507, 1509, 1510, 1512, 1513, 1515, 1516, 1518, 1519, 1521, 1522, 1524,
    1525, 1527, 1528, 1530, 1531, 1533, 1534, 1536, 1537, 1539, 1540, 1542,
    1543, 1545, 1546, 1548, 1549, 1551, 1552, 1554, 1555, 1557, 1558, 1560,
    1561, 1563, 1564, 1566, 1568, 1569, 1571, 1572, 1574, 1575, 1577, 1578,
    1580, 1581, 1583, 1584, 1586, 1588, 1589, 1591, 1592, 1594, 1595, 1597,
    1598, 1600, 1602, 1603, 1605, 1606, 1608, 1609, 1611, 1613, 1614, 1616,
    1617, 1619, 1620, 1622, 1624, 1625, 1627, 1628, 1630, 1632, 1633, 1635,
    1636, 1638, 1640, 1641, 1643, 1644, 1646, 1648, 1649, 1651, 1652, 1654,
    1656, 1657, 1659, 1660, 1662, 1664, 1665, 1667, 1669, 1670, 1672, 1674,
    1675, 1677, 1678, 1680, 1682, 1683, 1685, 1687, 1688, 1690, 1692, 1693,
    1695, 1697, 1698, 1700, 1702, 1703, 1705, 1707, 1708, 1710, 1712, 1713,
    1715, 1717, 1718, 1720, 1722, 1723, 1725, 1727, 1728, 1730, 1732, 1733,
    1735, 1737, 1738, 1740, 1742, 1744, 1745, 1747, 1749, 1750, 1752, 1754,
    1756, 1757, 1759, 1761, 1762, 1764, 1766, 1768, 1769, 1771, 1773, 1775,
    1776, 1778, 1780, 1781, 1783, 1785, 1787, 1788, 1790, 1792, 1794, 1795,
    1797, 1799, 1801, 1802, 1804, 1806, 1808, 1810, 1811, 1813, 1815, 1817,
    1818, 1820, 1822, 1824, 1825, 1827, 1829, 1831, 1833, 1834, 1836, 1838,
    1840, 1842, 1843, 1845, 1847, 1849, 1851, 1852, 1854, 1856, 1858, 1860,
    1861, 1863, 1865, 1867, 1869, 1871, 1872, 1874, 1876, 1878, 1880, 1882,
    1883, 1885, 1887, 1889, 1891, 1893, 1894, 1896, 1898, 1900, 1902, 1904,
    1906, 1907, 1909, 1911, 1913, 1915, 1917, 1919, 1921, 1922, 1924, 1926,
    1928, 1930, 1932, 1934, 1936, 1938, 1939, 1941, 1943, 1945, 1947, 1949,
    1951, 1953, 1955, 1957, 1958, 1960, 1962, 1964, 1966, 1968, 1970, 1972,
    1974, 1976, 1978, 1980, 1982, 1983, 1985, 1987, 1989, 1991, 1993, 1995,
    1997, 1999, 2001, 2003, 2005, 2007, 2009, 2011, 2013, 2015, 2017, 2019,
    2021, 2023, 2025, 2027, 2029, 2031, 2032, 2034, 2036, 2038, 2040, 2042,
    2044, 2046, 2048, 2050, 2052, 2054, 2056, 2058, 2060, 2062, 2065, 2067,
    2069, 2071, 2073, 2075, 2077, 2079, 2081, 2083, 2085, 2087, 2089, 2091,
    2093, 2095, 2097, 2099, 2101, 2103, 2105, 2107, 2109, 2111, 2113, 2116,
    2118, 2120, 2122, 2124, 2126, 2128, 2130, 2132, 2134, 2136, 2138, 2140,
    2143, 2145, 2147, 2149, 2151, 2153, 2155, 2157, 2159, 2161, 2164, 2166,
    2168, 2170, 2172, 2174, 2176, 2178, 2181, 2183, 2185, 2187, 2189, 2191,
    2193, 2196, 2198, 2200, 2202, 2204, 2206, 2208, 2211, 2213, 2215, 2217,
    2219, 2221, 2224, 2226, 2228, 2230, 2232, 2234, 2237, 2239, 2241, 2243,
    2245, 2248, 2250, 2252, 2254, 2256, 2259, 2261, 2263, 2265, 2267, 2270,
    2272, 2274, 2276, 2279, 2281, 2283, 2285, 2287, 2290, 2292, 2294, 2296,
    2299, 2301, 2303, 2305, 2308, 2310, 2312, 2314, 2317, 2319, 2321, 2323,
    2326, 2328, 2330, 2333, 2335, 2337, 2339, 2342, 2344, 2346, 2349, 2351,
    2353, 2355, 2358, 2360, 2362, 2365, 2367, 2369, 2372, 2374, 2376, 2379,
    2381, 2383, 2386, 2388, 2390, 2393, 2395, 2397, 2400, 2402, 2404, 2407,
    2409, 2411, 2414, 2416, 2418, 2421, 2423, 2425, 2428, 2430, 2433, 2435,
    2437, 2440, 2442, 2444, 2447, 2449, 2452, 2454, 2456, 2459, 2461, 2464,
    2466, 2468, 2471, 2473, 2476, 2478, 2481, 2483, 2485, 2488, 2490, 2493,
    2495, 2498, 2500, 2502, 2505, 2507, 2510, 2512, 2515, 2517, 2520, 2522,
    2525, 2527, 2529, 2532, 2534, 2537, 2539, 2542, 2544, 2547, 2549, 2552,
    2554, 2557, 2559, 2562, 2564, 2567, 2569, 2572, 2574, 2577, 2579, 2582,
    2584, 2587, 2589, 2592, 2595, 2597, 2600, 2602, 2605, 2607, 2610, 2612,
    2615, 2617, 2620, 2623, 2625, 2628, 2630, 2633, 2635, 2638, 2641, 2643,
    2646, 2648, 2651, 2653, 2656, 2659, 2661, 2664, 2666, 2669, 2672, 2674,
    2677, 2680, 2682, 2685, 2687, 2690, 2693, 2695, 2698, 2701, 2703, 2706,
    2708, 2711, 2714, 2716, 2719, 2722, 2724, 2727, 2730, 2732, 2735, 2738,
    2740, 2743, 2746, 2748, 2751, 2754, 2756, 2759, 2762, 2765, 2767, 2770,
    2773, 2775, 2778, 2781, 2784,
};

static int32_t const ExpAdjust[15] = {16384,  22268,  30266,  41135,  55909,
                                      75988,  103278, 140369, 190781, 259299,
                                      352423, 478993, 651019, 884827, 1202604};

int32_t CjjExp(int32_t x) {
  int32_t exptimes = 0;
  int32_t result;
  if (x > 0) {
    if (x > 14905) {
      return 0x7fffffff;
    }
    exptimes = x / 1024;
    x = x - exptimes * 1024;
    result = (Exp1024[x] * (ExpAdjust[exptimes])) >> (14 - exptimes);
  } else {
    if (x < -7098) {
      return 0;
    }
    exptimes = x / 1024 - 1;
    x = x - exptimes * 1024;
    result = (Exp1024[x] << (14 + exptimes)) / ExpAdjust[-exptimes];
  }
  return result;
}

int32_t SA_Divide_Round(int32_t a, int32_t b) {
  ZERO_PROTECT(b);
  return a > 0 ? (a + b / 2) / b : (a - b / 2) / b;
}

int32_t SA_Divide_ShiftRight(int32_t a, int32_t b) {
  return (a + (1 << (b - 1))) >> b;
}

void EnergyInit(int32_t *delayline, KEnergyVariable *var) {
  var->delayline = delayline;
  var->pt = delayline;
  var->data = 0;
  var->maxdata = 0;
  var->timer = 0;
  var->curenergy = 0;
  var->frameLen = ENERGY_DELAY_LEN;
  if (delayline != NULL) {
    SA_MemClear((int8_t *)delayline, ENERGY_DELAY_LEN * 4);
  }
}

void DelayEnergy(float *input, float *output, int32_t length,
                 KEnergyVariable *var) {
  float *inputend = input + length;
  int32_t *pt = var->pt;
  int32_t *delayline = var->delayline;
  int32_t data = var->data;
  int32_t inputdata;
  int32_t *delaylineend = var->delayline + ENERGY_DELAY_LEN;

  while (input < inputend) {
    inputdata =
        (int32_t)(*(input++));
    inputdata = abs(inputdata);
    data = data - *pt + inputdata;
    *pt = inputdata;
    pt++;
    if (pt >= delaylineend) {
      pt = delayline;
    }
    *(output++) = (float)(data >> ENERGY_DELAY_LEN_BIT);
  }
  var->pt = pt;
  var->data = data;
}

void DelayNormEnergy(int32_t *input, int32_t *output, int32_t length,
                     KEnergyVariable *var) {
  int32_t *inputend = input + length;
  int32_t *pt = var->pt;
  int32_t *delayline = var->delayline;
  int32_t data = var->data;
  int32_t inputdata;
  int32_t *delaylineend = var->delayline + ENERGY_DELAY_LEN;

  while (input < inputend) {
    inputdata = *(input++);
    inputdata = (inputdata * inputdata) >> ENERGY_DELAY_LEN_BIT;
    data = data - *pt + inputdata;
    *pt = inputdata;
    pt++;
    if (pt >= delaylineend) {
      pt = delayline;
    }
    *(output++) = data;
  }
  var->pt = pt;
  var->data = data;
}

void EnergyMax(int32_t *input, int32_t *output, int32_t monolength,
               int32_t channel, KEnergyVariable *var) {
  int32_t data, data2;
  int32_t curenergy;
  int32_t n;
  int32_t EnergySampleNum, maxdata;
  int32_t sampleEnergy;

  EnergySampleNum = var->timer;
  maxdata = var->maxdata;
  curenergy = var->curenergy;

  for (n = 0; n < monolength; n++) {
    if (channel == 1) {
      data = abs(input[n]);
    } else {
      data = abs(input[n * 2]);
      data2 = abs(input[n * 2 + 1]);
      data = MAX(data, data2);
    }

    if (data > maxdata) {
      maxdata = data;
    }
    EnergySampleNum++;

    sampleEnergy = MAX(curenergy, maxdata);

    output[n] = sampleEnergy;

    if (EnergySampleNum >= var->frameLen) {
      curenergy = maxdata;
      EnergySampleNum = 0;
      maxdata = 0;
    }
  }

  var->timer = EnergySampleNum;
  var->maxdata = maxdata;
  var->curenergy = curenergy;
}

void EnergySetFrameLen(int32_t frameLen, KEnergyVariable *var) {
  if (frameLen < 1) {
    frameLen = 1;
  }
  var->frameLen = frameLen;
}

void ZeropassInit(int32_t *delayline, ZeropassVariable *var) {
  var->delayline = delayline;
  var->pt = delayline;
  var->data = 0;
  var->maxdata = 0;
  var->timer = 0;
  var->curenergy = 0;
  var->frameLen = ENERGY_DELAY_LEN;
  var->preInput = 0;
  if (delayline != NULL) {
    SA_MemClear((int8_t *)delayline, ENERGY_DELAY_LEN * 4);
  }
}

void DelayZeropass(float *input, float *output, int32_t length,
                   ZeropassVariable *var) {
  float *inputend = input + length;
  int32_t *pt = var->pt;
  int32_t *delayline = var->delayline;
  int32_t data = var->data;
  int32_t inputdata;
  int32_t *delaylineend = var->delayline + ENERGY_DELAY_LEN;
  int32_t preInput = var->preInput;

  while (input < inputend) {
    inputdata =
        (int32_t)(*(input++));
    int32_t zeropass = 0;
    if (inputdata * preInput <= 0) zeropass = 1;
    preInput = inputdata;
    data = data - *pt + zeropass;
    *pt = zeropass;
    pt++;
    if (pt >= delaylineend) {
      pt = delayline;
    }
    *(output++) = (float)data / 512.f;
  }
  var->pt = pt;
  var->data = data;
  var->preInput = preInput;
}

static int32_t s_randomSeed = 1;
static int32_t s_randomNum = 674839201;

int32_t SA_getRandomNum(int32_t maxData) {
  int32_t data;
  s_randomNum = s_randomNum * s_randomNum + s_randomSeed;
  s_randomSeed += 327;
  data = s_randomNum >> 16;
  data = data * maxData >> 15;
  return data;
}
void SA_GetRandomBuffer(void *buffer, int32_t bufferByteSize,
                        int32_t format32bitOrNot, int32_t repeatOrNot,
                        int32_t maxData) {
  int32_t i;
  int16_t *ShortPt;
  int32_t *IntPt;
  int32_t dataLength;
  int32_t data;

  ShortPt = (int16_t *)buffer;

  if (format32bitOrNot == 1) {
    dataLength = bufferByteSize / 4;
    IntPt = (int32_t *)buffer;
    if (repeatOrNot == 1) {
      for (i = 0; i < dataLength / 2; i++) {
        data = SA_getRandomNum(maxData);
        IntPt[i * 2] = data;
        IntPt[i * 2 + 1] = data;
      }
    } else {
      for (i = 0; i < dataLength; i++) {
        IntPt[i] = SA_getRandomNum(maxData);
      }
    }
  } else {
    dataLength = bufferByteSize / 2;
    ShortPt = (int16_t *)buffer;
    if (repeatOrNot == 1) {
      for (i = 0; i < dataLength / 2; i++) {
        data = SA_getRandomNum(maxData);
        ShortPt[i * 2] = (int16_t)data;
        ShortPt[i * 2 + 1] = (int16_t)data;
      }
    } else {
      for (i = 0; i < dataLength; i++) {
        ShortPt[i] = (int16_t)SA_getRandomNum(maxData);
      }
    }
  }
}

void DryWetCalc(int32_t *dry, int32_t *wet, int32_t dry_wet) {
  if (dry_wet > 0) {
    *wet = 128;
    *dry = (64 - dry_wet) * (64 - dry_wet) >> 5;
  } else {
    *wet = (64 + dry_wet) * (64 + dry_wet) >> 5;
    *dry = 128;
  }
}

static int32_t const NormTable[129] = {
    8192,  8192,  8193,  8194,  8196,  8198,  8201,  8204,  8208,  8212,  8217,
    8222,  8228,  8234,  8241,  8248,  8256,  8264,  8273,  8282,  8291,  8302,
    8312,  8323,  8335,  8347,  8359,  8372,  8386,  8400,  8414,  8429,  8444,
    8460,  8476,  8493,  8510,  8527,  8545,  8564,  8583,  8602,  8622,  8642,
    8662,  8684,  8705,  8727,  8749,  8772,  8795,  8818,  8842,  8866,  8891,
    8916,  8942,  8968,  8994,  9020,  9047,  9075,  9102,  9130,  9159,  9188,
    9217,  9246,  9276,  9306,  9337,  9368,  9399,  9431,  9462,  9495,  9527,
    9560,  9593,  9627,  9660,  9694,  9729,  9764,  9798,  9834,  9869,  9905,
    9941,  9978,  10014, 10051, 10088, 10126, 10164, 10202, 10240, 10279, 10317,
    10356, 10396, 10435, 10475, 10515, 10555, 10596, 10636, 10677, 10718, 10760,
    10801, 10843, 10885, 10928, 10970, 11013, 11056, 11099, 11142, 11185, 11229,
    11273, 11317, 11361, 11406, 11450, 11495, 11540, 11585,
};

int32_t CjjNorm(int32_t a, int32_t b) {
  int32_t temp;
  int32_t pos;
  int32_t res;
  if (a == 0) {
    return b;
  }
  if (a < 0) {
    a = -a;
  }
  if (b < 0) {
    b = -b;
  }
  if (b > a) {
    temp = b;
    b = a;
    a = temp;
  }

  pos = (int32_t)(((int64_t)b * 4096 + a / 2) / a);
  res = LookUpTable(NormTable, 4096 / 128, pos);

  res = (int32_t)(((int64_t)res * a + 4096) >> 13);
  return res;
}

static void SA_swap(int32_t *a, int32_t *b) {
  int32_t t = *a;
  *a = *b;
  *b = t;
}

static int SA_partition(int32_t array[], int low, int high) {
  int32_t pivot = array[high];
  int i;
  int j;

  i = (low - 1);
  for (j = low; j < high; j++) {
    if (array[j] <= pivot) {
      i++;
      SA_swap(&array[i], &array[j]);
    }
  }
  SA_swap(&array[i + 1], &array[high]);
  return (i + 1);
}

static void SA_quickSortEmbed(int32_t array[], int low, int high) {
  int pi;

  if (low < high) {
    pi = SA_partition(array, low, high);
    SA_quickSortEmbed(array, low, pi - 1);
    SA_quickSortEmbed(array, pi + 1, high);
  }
}

void SA_QuickSort(int32_t *input, int32_t *output, int32_t dataNum) {
  if (output != input) {
    SA_Memcpy((int8_t *)output, (int8_t *)input, dataNum * INT32SIZE);
  }
  SA_quickSortEmbed(output, 0, dataNum - 1);
}

void FF_Init(KFifo *var, int32_t sampleNum, int32_t bitFormat, int8_t *buffer) {
  var->FifoBuffer = buffer;

  var->FifoFormatBit = bitFormat;

  var->sampleNum = sampleNum;

  if (bitFormat == PCM_FORMAT_32BIT || bitFormat == PCM_FORMAT_FLOAT) {
    var->FifoDataBit = 4;
  } else {
    var->FifoDataBit = 2;
  }
  var->byteLen = sampleNum * var->FifoDataBit;
  SA_MemClear(buffer, var->byteLen);
  var->FifoEnd = buffer + var->FifoDataBit * sampleNum;
  var->FifoRdPt = buffer;
  var->FifoWrPt = buffer;
}

void FF_Reset(KFifo *var) {
  SA_MemClear(var->FifoBuffer, var->byteLen);
  var->FifoRdPt = var->FifoBuffer;
  var->FifoWrPt = var->FifoBuffer;
}

void FF_Clear(KFifo *var) { SA_MemClear(var->FifoBuffer, var->byteLen); }

int32_t FF_GetReadSampleNum(KFifo *var) {
  int32_t restLen;
  restLen = (int32_t)(var->FifoWrPt - var->FifoRdPt);
  if (restLen < 0) {
    restLen += var->byteLen;
  }
  restLen /= var->FifoDataBit;
  return restLen;
}

void FF_AlighRdPt(KFifo *var) { var->FifoRdPt = var->FifoWrPt; }

void FF_WriteOneSample(int32_t input, KFifo *var) {
  switch (var->FifoFormatBit) {
    case PCM_FORMAT_32BIT:
      *((int32_t *)var->FifoWrPt) = input;
      break;
    case PCM_FORMAT_FLOAT:
      *(float *)var->FifoWrPt = (float)input;
      break;
    case PCM_FORMAT_16BIT:
      INT16DISTRICT(*(int16_t *)var->FifoWrPt, input);
      break;
    default:
      break;
  }
  var->FifoWrPt += var->FifoDataBit;
  if (var->FifoWrPt >= var->FifoEnd) {
    var->FifoWrPt = var->FifoBuffer;
  }
}

void FF_WriteFifo(int8_t *input, int32_t sampleNum, KFifo *var) {
  int32_t restLen;
  int32_t writeByte;

  writeByte = var->FifoDataBit * sampleNum;
  while (writeByte > var->byteLen) {
    writeByte -= var->byteLen;
  }

  restLen = (int32_t)(var->FifoEnd - var->FifoWrPt);
  restLen = MIN(restLen, writeByte);

  SA_Memcpy(var->FifoWrPt, input, restLen);

  if (restLen < writeByte) {
    SA_Memcpy(var->FifoBuffer, input + restLen, writeByte - restLen);
    var->FifoWrPt = var->FifoBuffer + writeByte - restLen;
  } else {
    var->FifoWrPt += writeByte;
    if (var->FifoWrPt >= var->FifoEnd) {
      var->FifoWrPt -= var->byteLen;
    }
  }
}

void FF_ReadFifo(int8_t *output, int32_t sampleNum, KFifo *var) {
  int32_t restLen;
  int32_t readByte;

  readByte = var->FifoDataBit * sampleNum;

  while (readByte > var->byteLen) {
    readByte -= var->byteLen;
  }
  restLen = (int32_t)(var->FifoEnd - var->FifoRdPt);
  restLen = MIN(restLen, readByte);

  SA_Memcpy(output, var->FifoRdPt, restLen);
  if (restLen < readByte) {
    SA_Memcpy(output + restLen, var->FifoBuffer, readByte - restLen);
    var->FifoRdPt = var->FifoBuffer + readByte - restLen;
  } else {
    var->FifoRdPt += readByte;
    if (var->FifoRdPt >= var->FifoEnd) {
      var->FifoRdPt -= var->byteLen;
    }
  }
}

void FF_ReadFifoWithoutMove(int8_t *output, int32_t sampleOffset,
                            int32_t sampleNum, KFifo *var) {
  int32_t restLen;
  int32_t readByte;
  int8_t *position;
  DISTRICT(sampleOffset, -var->sampleNum, var->sampleNum);

  readByte = var->FifoDataBit * sampleNum;
  position = var->FifoRdPt - sampleOffset * var->FifoDataBit;
  if (position >= var->FifoEnd) {
    position -= var->byteLen;
  }
  if (position < var->FifoBuffer) {
    position += var->byteLen;
  }
  while (readByte > var->byteLen) {
    readByte -= var->byteLen;
  }
  restLen =
      (int32_t)(var->FifoEnd -
                position);
  restLen = MIN(restLen, readByte);

  SA_Memcpy(output, position, restLen);
  if (restLen < readByte) {
    SA_Memcpy(output + restLen, var->FifoBuffer, readByte - restLen);
  }
}

void FF_ReadFifoAndClear(int8_t *output, int32_t sampleNum, KFifo *var) {
  int32_t restLen;
  int32_t readByte;

  readByte = var->FifoDataBit * sampleNum;

  while (readByte > var->byteLen) {
    readByte -= var->byteLen;
  }
  restLen = (int32_t)(var->FifoEnd - var->FifoRdPt);
  restLen = MIN(restLen, readByte);

  SA_Memcpy(output, var->FifoRdPt, restLen);
  SA_MemClear(var->FifoRdPt, restLen);
  if (restLen < readByte) {
    SA_Memcpy(output + restLen, var->FifoBuffer, readByte - restLen);
    SA_MemClear(var->FifoBuffer, readByte - restLen);
    var->FifoRdPt = var->FifoBuffer + readByte - restLen;
  } else {
    var->FifoRdPt += readByte;
    if (var->FifoRdPt >= var->FifoEnd) {
      var->FifoRdPt -= var->byteLen;
    }
  }
}

static void overlapBuffer(int8_t *output, int8_t *input, int32_t byteNum,
                          int32_t formatBit) {
  float *ptF, *inF;
  int32_t *pt32, *in32;
  int16_t *pt16, *in16;
  int32_t loopTimes;
  int32_t outdata;
  int32_t i;

  switch (formatBit) {
    case PCM_FORMAT_32BIT:
      in32 = (int32_t *)input;
      pt32 = (int32_t *)output;
      loopTimes = byteNum / 4;
      for (i = 0; i < loopTimes; i++) {
        pt32[i] += in32[i];
      }
      break;
    case PCM_FORMAT_FLOAT:
      inF = (float *)input;
      ptF = (float *)output;
      loopTimes = byteNum / 4;
#ifdef USE_SHARC_LIB
      vecvaddf(ptF, inF, ptF, loopTimes);
#else
      for (i = 0; i < loopTimes; i++) {
        ptF[i] += inF[i];
      }
#endif
      break;
    case PCM_FORMAT_16BIT:
      in16 = (int16_t *)input;
      pt16 = (int16_t *)output;
      loopTimes = byteNum / 2;
      for (i = 0; i < loopTimes; i++) {
        outdata =
            (int32_t)pt16[i] +
            (int32_t)
                in16[i];
        INT16DISTRICT(pt16[i], outdata);
      }
      break;
    default:
      break;
  }
}

void FF_OverlapFifo(int8_t *input, int32_t sampleNum, int32_t sampleOffset,
                    KFifo *var) {
  int8_t *position;
  int32_t restLen;
  int32_t writeByte;

  DISTRICT(sampleOffset, -var->sampleNum, var->sampleNum);

  writeByte = var->FifoDataBit * sampleNum;
  position = var->FifoWrPt - sampleOffset * var->FifoDataBit;

  if (position >= var->FifoEnd) {
    position -= var->byteLen;
  }

  if (position < var->FifoBuffer) {
    position += var->byteLen;
  }
#if 0
	restLen = position - var->FifoRdPt;
	while(restLen < 0)
	{
		restLen += var->byteLen;
	}
	if(restLen < 0 || restLen > var->byteLen / 2)
	{
		printf("hi");
	}
#endif
  while (writeByte > var->byteLen) {
    writeByte -= var->byteLen;
  }
  restLen =
      (int32_t)(var->FifoEnd -
                position);
  restLen = MIN(restLen, writeByte);

  overlapBuffer(position, (int8_t *)input, restLen, var->FifoFormatBit);

  if (restLen < writeByte) {
    overlapBuffer(var->FifoBuffer, ((int8_t *)input) + restLen,
                  writeByte - restLen, var->FifoFormatBit);
  }
}

float FF_ReadOneSampleF(int32_t sampleOffset, KFifo *var) {
  int8_t *position;
  DISTRICT(sampleOffset, -var->sampleNum, var->sampleNum);

  position = var->FifoRdPt - sampleOffset * var->FifoDataBit;
  while (position < var->FifoBuffer) {
    position += var->byteLen;
  }

  switch (var->FifoFormatBit) {
    case PCM_FORMAT_32BIT:
      return (float)(*(int32_t *)position);
    case PCM_FORMAT_FLOAT:
      return (*(float *)position);
    case PCM_FORMAT_16BIT:
      return (float)(*(int16_t *)position);
    default:
      return 0;
  }
}

int32_t FF_ReadOneSample(int32_t sampleOffset, KFifo *var) {
  int8_t *position;
  DISTRICT(sampleOffset, -var->sampleNum, var->sampleNum);

  position = var->FifoRdPt - sampleOffset * var->FifoDataBit;
  while (position < var->FifoBuffer) {
    position += var->byteLen;
  }

  switch (var->FifoFormatBit) {
    case PCM_FORMAT_32BIT:
      return *(int32_t *)position;
    case PCM_FORMAT_FLOAT:
      return (int32_t)(*(float *)position);
    case PCM_FORMAT_16BIT:
      return (int32_t)(*(int16_t *)position);
    default:
      return 0;
  }
}

int32_t FF_ReadOneSampleAndGo(KFifo *var) {
  int8_t *position;

  position = var->FifoRdPt;
  var->FifoRdPt += var->FifoDataBit;
  if (var->FifoRdPt >= var->FifoEnd) {
    var->FifoRdPt -= var->byteLen;
  }

  if (var->FifoFormatBit == PCM_FORMAT_32BIT) {
    return *(int32_t *)position;
  } else {
    return (int32_t)(*(int16_t *)position);
  }
}

int8_t *FF_GetRdPt(KFifo *var) { return var->FifoRdPt; }

void FF_MoveRdPt(KFifo *var, int32_t sampleNum) {
  var->FifoRdPt += sampleNum * var->FifoDataBit;
  if (var->FifoRdPt >= var->FifoEnd) {
    var->FifoRdPt -= var->byteLen;
  }
}

void FF_MoveWrPt(KFifo *var, int32_t sampleNum) {
  int32_t byteNum;
  byteNum = var->FifoDataBit * sampleNum;

  byteNum = MIN(byteNum, var->byteLen);

  var->FifoWrPt += byteNum;
  if (var->FifoWrPt >= var->FifoEnd) {
    var->FifoWrPt -= var->byteLen;
  }
}

int8_t *FF_GetWrPt(KFifo *var) { return var->FifoWrPt; }

void FF_SetRdDelay(int32_t sampleDelay, KFifo *var) {
  int8_t *pt;
  if (sampleDelay >= var->byteLen / var->FifoDataBit) {
    sampleDelay = var->byteLen / var->FifoDataBit - 1;
  }
  pt = var->FifoWrPt - sampleDelay * var->FifoDataBit;
  if (pt < var->FifoBuffer) {
    pt += var->byteLen;
  }
  var->FifoRdPt = pt;
}

static int16_t const cent_table[100] = {
    0,    38,   76,   114,  152,  190,  228,  266,  304,  342,  380,  418,
    456,  494,  532,  570,  608,  647,  685,  723,  761,  800,  838,  876,
    915,  953,  992,  1030, 1069, 1107, 1146, 1184, 1223, 1261, 1300, 1338,
    1377, 1416, 1454, 1493, 1532, 1571, 1609, 1648, 1687, 1726, 1765, 1804,
    1842, 1881, 1920, 1959, 1998, 2037, 2076, 2115, 2155, 2194, 2233, 2272,
    2311, 2350, 2390, 2429, 2468, 2507, 2547, 2586, 2625, 2665, 2704, 2744,
    2783, 2823, 2862, 2902, 2941, 2981, 3020, 3060, 3099, 3139, 3179, 3219,
    3258, 3298, 3338, 3378, 3417, 3457, 3497, 3537, 3577, 3617, 3657, 3697,
    3737, 3777, 3817, 3857,
};

static int32_t const note_table[51] = {
    -50072, -49152, -48178, -47146, -46052, -44893, -43666, -42366, -40988,
    -39528, -37982, -36343, -34607, -32768, -30820, -28755, -26568, -24251,
    -21796, -19195, -16439, -13520, -10427, -7150,  -3678,  0,      3897,
    8026,   12400,  17034,  21944,  27146,  32657,  38496,  44682,  51236,
    58179,  65536,  73330,  81587,  90336,  99604,  109424, 119828, 130850,
    142528, 154900, 168008, 181895, 196608, 212196};

int32_t SA_Cent2Rate(int32_t cent) {
  int32_t note;
  int32_t rate;

  if (cent >= 0) {
    note = ((int32_t)(cent / 100));
    cent = cent - note * 100;
  } else {
    note = ((int32_t)(cent / 100)) - 1;
    cent = cent - note * 100;
    if (cent == 100) {
      note++;
      cent = 0;
    }
  }
  rate = (note_table[note + 25] * cent_table[cent] >> 16) +
         note_table[note + 25] + cent_table[cent];
  return rate;
}
