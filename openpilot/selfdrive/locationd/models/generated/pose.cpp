#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_4997991864758665122) {
   out_4997991864758665122[0] = delta_x[0] + nom_x[0];
   out_4997991864758665122[1] = delta_x[1] + nom_x[1];
   out_4997991864758665122[2] = delta_x[2] + nom_x[2];
   out_4997991864758665122[3] = delta_x[3] + nom_x[3];
   out_4997991864758665122[4] = delta_x[4] + nom_x[4];
   out_4997991864758665122[5] = delta_x[5] + nom_x[5];
   out_4997991864758665122[6] = delta_x[6] + nom_x[6];
   out_4997991864758665122[7] = delta_x[7] + nom_x[7];
   out_4997991864758665122[8] = delta_x[8] + nom_x[8];
   out_4997991864758665122[9] = delta_x[9] + nom_x[9];
   out_4997991864758665122[10] = delta_x[10] + nom_x[10];
   out_4997991864758665122[11] = delta_x[11] + nom_x[11];
   out_4997991864758665122[12] = delta_x[12] + nom_x[12];
   out_4997991864758665122[13] = delta_x[13] + nom_x[13];
   out_4997991864758665122[14] = delta_x[14] + nom_x[14];
   out_4997991864758665122[15] = delta_x[15] + nom_x[15];
   out_4997991864758665122[16] = delta_x[16] + nom_x[16];
   out_4997991864758665122[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8052948686458907822) {
   out_8052948686458907822[0] = -nom_x[0] + true_x[0];
   out_8052948686458907822[1] = -nom_x[1] + true_x[1];
   out_8052948686458907822[2] = -nom_x[2] + true_x[2];
   out_8052948686458907822[3] = -nom_x[3] + true_x[3];
   out_8052948686458907822[4] = -nom_x[4] + true_x[4];
   out_8052948686458907822[5] = -nom_x[5] + true_x[5];
   out_8052948686458907822[6] = -nom_x[6] + true_x[6];
   out_8052948686458907822[7] = -nom_x[7] + true_x[7];
   out_8052948686458907822[8] = -nom_x[8] + true_x[8];
   out_8052948686458907822[9] = -nom_x[9] + true_x[9];
   out_8052948686458907822[10] = -nom_x[10] + true_x[10];
   out_8052948686458907822[11] = -nom_x[11] + true_x[11];
   out_8052948686458907822[12] = -nom_x[12] + true_x[12];
   out_8052948686458907822[13] = -nom_x[13] + true_x[13];
   out_8052948686458907822[14] = -nom_x[14] + true_x[14];
   out_8052948686458907822[15] = -nom_x[15] + true_x[15];
   out_8052948686458907822[16] = -nom_x[16] + true_x[16];
   out_8052948686458907822[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6183278913812428707) {
   out_6183278913812428707[0] = 1.0;
   out_6183278913812428707[1] = 0.0;
   out_6183278913812428707[2] = 0.0;
   out_6183278913812428707[3] = 0.0;
   out_6183278913812428707[4] = 0.0;
   out_6183278913812428707[5] = 0.0;
   out_6183278913812428707[6] = 0.0;
   out_6183278913812428707[7] = 0.0;
   out_6183278913812428707[8] = 0.0;
   out_6183278913812428707[9] = 0.0;
   out_6183278913812428707[10] = 0.0;
   out_6183278913812428707[11] = 0.0;
   out_6183278913812428707[12] = 0.0;
   out_6183278913812428707[13] = 0.0;
   out_6183278913812428707[14] = 0.0;
   out_6183278913812428707[15] = 0.0;
   out_6183278913812428707[16] = 0.0;
   out_6183278913812428707[17] = 0.0;
   out_6183278913812428707[18] = 0.0;
   out_6183278913812428707[19] = 1.0;
   out_6183278913812428707[20] = 0.0;
   out_6183278913812428707[21] = 0.0;
   out_6183278913812428707[22] = 0.0;
   out_6183278913812428707[23] = 0.0;
   out_6183278913812428707[24] = 0.0;
   out_6183278913812428707[25] = 0.0;
   out_6183278913812428707[26] = 0.0;
   out_6183278913812428707[27] = 0.0;
   out_6183278913812428707[28] = 0.0;
   out_6183278913812428707[29] = 0.0;
   out_6183278913812428707[30] = 0.0;
   out_6183278913812428707[31] = 0.0;
   out_6183278913812428707[32] = 0.0;
   out_6183278913812428707[33] = 0.0;
   out_6183278913812428707[34] = 0.0;
   out_6183278913812428707[35] = 0.0;
   out_6183278913812428707[36] = 0.0;
   out_6183278913812428707[37] = 0.0;
   out_6183278913812428707[38] = 1.0;
   out_6183278913812428707[39] = 0.0;
   out_6183278913812428707[40] = 0.0;
   out_6183278913812428707[41] = 0.0;
   out_6183278913812428707[42] = 0.0;
   out_6183278913812428707[43] = 0.0;
   out_6183278913812428707[44] = 0.0;
   out_6183278913812428707[45] = 0.0;
   out_6183278913812428707[46] = 0.0;
   out_6183278913812428707[47] = 0.0;
   out_6183278913812428707[48] = 0.0;
   out_6183278913812428707[49] = 0.0;
   out_6183278913812428707[50] = 0.0;
   out_6183278913812428707[51] = 0.0;
   out_6183278913812428707[52] = 0.0;
   out_6183278913812428707[53] = 0.0;
   out_6183278913812428707[54] = 0.0;
   out_6183278913812428707[55] = 0.0;
   out_6183278913812428707[56] = 0.0;
   out_6183278913812428707[57] = 1.0;
   out_6183278913812428707[58] = 0.0;
   out_6183278913812428707[59] = 0.0;
   out_6183278913812428707[60] = 0.0;
   out_6183278913812428707[61] = 0.0;
   out_6183278913812428707[62] = 0.0;
   out_6183278913812428707[63] = 0.0;
   out_6183278913812428707[64] = 0.0;
   out_6183278913812428707[65] = 0.0;
   out_6183278913812428707[66] = 0.0;
   out_6183278913812428707[67] = 0.0;
   out_6183278913812428707[68] = 0.0;
   out_6183278913812428707[69] = 0.0;
   out_6183278913812428707[70] = 0.0;
   out_6183278913812428707[71] = 0.0;
   out_6183278913812428707[72] = 0.0;
   out_6183278913812428707[73] = 0.0;
   out_6183278913812428707[74] = 0.0;
   out_6183278913812428707[75] = 0.0;
   out_6183278913812428707[76] = 1.0;
   out_6183278913812428707[77] = 0.0;
   out_6183278913812428707[78] = 0.0;
   out_6183278913812428707[79] = 0.0;
   out_6183278913812428707[80] = 0.0;
   out_6183278913812428707[81] = 0.0;
   out_6183278913812428707[82] = 0.0;
   out_6183278913812428707[83] = 0.0;
   out_6183278913812428707[84] = 0.0;
   out_6183278913812428707[85] = 0.0;
   out_6183278913812428707[86] = 0.0;
   out_6183278913812428707[87] = 0.0;
   out_6183278913812428707[88] = 0.0;
   out_6183278913812428707[89] = 0.0;
   out_6183278913812428707[90] = 0.0;
   out_6183278913812428707[91] = 0.0;
   out_6183278913812428707[92] = 0.0;
   out_6183278913812428707[93] = 0.0;
   out_6183278913812428707[94] = 0.0;
   out_6183278913812428707[95] = 1.0;
   out_6183278913812428707[96] = 0.0;
   out_6183278913812428707[97] = 0.0;
   out_6183278913812428707[98] = 0.0;
   out_6183278913812428707[99] = 0.0;
   out_6183278913812428707[100] = 0.0;
   out_6183278913812428707[101] = 0.0;
   out_6183278913812428707[102] = 0.0;
   out_6183278913812428707[103] = 0.0;
   out_6183278913812428707[104] = 0.0;
   out_6183278913812428707[105] = 0.0;
   out_6183278913812428707[106] = 0.0;
   out_6183278913812428707[107] = 0.0;
   out_6183278913812428707[108] = 0.0;
   out_6183278913812428707[109] = 0.0;
   out_6183278913812428707[110] = 0.0;
   out_6183278913812428707[111] = 0.0;
   out_6183278913812428707[112] = 0.0;
   out_6183278913812428707[113] = 0.0;
   out_6183278913812428707[114] = 1.0;
   out_6183278913812428707[115] = 0.0;
   out_6183278913812428707[116] = 0.0;
   out_6183278913812428707[117] = 0.0;
   out_6183278913812428707[118] = 0.0;
   out_6183278913812428707[119] = 0.0;
   out_6183278913812428707[120] = 0.0;
   out_6183278913812428707[121] = 0.0;
   out_6183278913812428707[122] = 0.0;
   out_6183278913812428707[123] = 0.0;
   out_6183278913812428707[124] = 0.0;
   out_6183278913812428707[125] = 0.0;
   out_6183278913812428707[126] = 0.0;
   out_6183278913812428707[127] = 0.0;
   out_6183278913812428707[128] = 0.0;
   out_6183278913812428707[129] = 0.0;
   out_6183278913812428707[130] = 0.0;
   out_6183278913812428707[131] = 0.0;
   out_6183278913812428707[132] = 0.0;
   out_6183278913812428707[133] = 1.0;
   out_6183278913812428707[134] = 0.0;
   out_6183278913812428707[135] = 0.0;
   out_6183278913812428707[136] = 0.0;
   out_6183278913812428707[137] = 0.0;
   out_6183278913812428707[138] = 0.0;
   out_6183278913812428707[139] = 0.0;
   out_6183278913812428707[140] = 0.0;
   out_6183278913812428707[141] = 0.0;
   out_6183278913812428707[142] = 0.0;
   out_6183278913812428707[143] = 0.0;
   out_6183278913812428707[144] = 0.0;
   out_6183278913812428707[145] = 0.0;
   out_6183278913812428707[146] = 0.0;
   out_6183278913812428707[147] = 0.0;
   out_6183278913812428707[148] = 0.0;
   out_6183278913812428707[149] = 0.0;
   out_6183278913812428707[150] = 0.0;
   out_6183278913812428707[151] = 0.0;
   out_6183278913812428707[152] = 1.0;
   out_6183278913812428707[153] = 0.0;
   out_6183278913812428707[154] = 0.0;
   out_6183278913812428707[155] = 0.0;
   out_6183278913812428707[156] = 0.0;
   out_6183278913812428707[157] = 0.0;
   out_6183278913812428707[158] = 0.0;
   out_6183278913812428707[159] = 0.0;
   out_6183278913812428707[160] = 0.0;
   out_6183278913812428707[161] = 0.0;
   out_6183278913812428707[162] = 0.0;
   out_6183278913812428707[163] = 0.0;
   out_6183278913812428707[164] = 0.0;
   out_6183278913812428707[165] = 0.0;
   out_6183278913812428707[166] = 0.0;
   out_6183278913812428707[167] = 0.0;
   out_6183278913812428707[168] = 0.0;
   out_6183278913812428707[169] = 0.0;
   out_6183278913812428707[170] = 0.0;
   out_6183278913812428707[171] = 1.0;
   out_6183278913812428707[172] = 0.0;
   out_6183278913812428707[173] = 0.0;
   out_6183278913812428707[174] = 0.0;
   out_6183278913812428707[175] = 0.0;
   out_6183278913812428707[176] = 0.0;
   out_6183278913812428707[177] = 0.0;
   out_6183278913812428707[178] = 0.0;
   out_6183278913812428707[179] = 0.0;
   out_6183278913812428707[180] = 0.0;
   out_6183278913812428707[181] = 0.0;
   out_6183278913812428707[182] = 0.0;
   out_6183278913812428707[183] = 0.0;
   out_6183278913812428707[184] = 0.0;
   out_6183278913812428707[185] = 0.0;
   out_6183278913812428707[186] = 0.0;
   out_6183278913812428707[187] = 0.0;
   out_6183278913812428707[188] = 0.0;
   out_6183278913812428707[189] = 0.0;
   out_6183278913812428707[190] = 1.0;
   out_6183278913812428707[191] = 0.0;
   out_6183278913812428707[192] = 0.0;
   out_6183278913812428707[193] = 0.0;
   out_6183278913812428707[194] = 0.0;
   out_6183278913812428707[195] = 0.0;
   out_6183278913812428707[196] = 0.0;
   out_6183278913812428707[197] = 0.0;
   out_6183278913812428707[198] = 0.0;
   out_6183278913812428707[199] = 0.0;
   out_6183278913812428707[200] = 0.0;
   out_6183278913812428707[201] = 0.0;
   out_6183278913812428707[202] = 0.0;
   out_6183278913812428707[203] = 0.0;
   out_6183278913812428707[204] = 0.0;
   out_6183278913812428707[205] = 0.0;
   out_6183278913812428707[206] = 0.0;
   out_6183278913812428707[207] = 0.0;
   out_6183278913812428707[208] = 0.0;
   out_6183278913812428707[209] = 1.0;
   out_6183278913812428707[210] = 0.0;
   out_6183278913812428707[211] = 0.0;
   out_6183278913812428707[212] = 0.0;
   out_6183278913812428707[213] = 0.0;
   out_6183278913812428707[214] = 0.0;
   out_6183278913812428707[215] = 0.0;
   out_6183278913812428707[216] = 0.0;
   out_6183278913812428707[217] = 0.0;
   out_6183278913812428707[218] = 0.0;
   out_6183278913812428707[219] = 0.0;
   out_6183278913812428707[220] = 0.0;
   out_6183278913812428707[221] = 0.0;
   out_6183278913812428707[222] = 0.0;
   out_6183278913812428707[223] = 0.0;
   out_6183278913812428707[224] = 0.0;
   out_6183278913812428707[225] = 0.0;
   out_6183278913812428707[226] = 0.0;
   out_6183278913812428707[227] = 0.0;
   out_6183278913812428707[228] = 1.0;
   out_6183278913812428707[229] = 0.0;
   out_6183278913812428707[230] = 0.0;
   out_6183278913812428707[231] = 0.0;
   out_6183278913812428707[232] = 0.0;
   out_6183278913812428707[233] = 0.0;
   out_6183278913812428707[234] = 0.0;
   out_6183278913812428707[235] = 0.0;
   out_6183278913812428707[236] = 0.0;
   out_6183278913812428707[237] = 0.0;
   out_6183278913812428707[238] = 0.0;
   out_6183278913812428707[239] = 0.0;
   out_6183278913812428707[240] = 0.0;
   out_6183278913812428707[241] = 0.0;
   out_6183278913812428707[242] = 0.0;
   out_6183278913812428707[243] = 0.0;
   out_6183278913812428707[244] = 0.0;
   out_6183278913812428707[245] = 0.0;
   out_6183278913812428707[246] = 0.0;
   out_6183278913812428707[247] = 1.0;
   out_6183278913812428707[248] = 0.0;
   out_6183278913812428707[249] = 0.0;
   out_6183278913812428707[250] = 0.0;
   out_6183278913812428707[251] = 0.0;
   out_6183278913812428707[252] = 0.0;
   out_6183278913812428707[253] = 0.0;
   out_6183278913812428707[254] = 0.0;
   out_6183278913812428707[255] = 0.0;
   out_6183278913812428707[256] = 0.0;
   out_6183278913812428707[257] = 0.0;
   out_6183278913812428707[258] = 0.0;
   out_6183278913812428707[259] = 0.0;
   out_6183278913812428707[260] = 0.0;
   out_6183278913812428707[261] = 0.0;
   out_6183278913812428707[262] = 0.0;
   out_6183278913812428707[263] = 0.0;
   out_6183278913812428707[264] = 0.0;
   out_6183278913812428707[265] = 0.0;
   out_6183278913812428707[266] = 1.0;
   out_6183278913812428707[267] = 0.0;
   out_6183278913812428707[268] = 0.0;
   out_6183278913812428707[269] = 0.0;
   out_6183278913812428707[270] = 0.0;
   out_6183278913812428707[271] = 0.0;
   out_6183278913812428707[272] = 0.0;
   out_6183278913812428707[273] = 0.0;
   out_6183278913812428707[274] = 0.0;
   out_6183278913812428707[275] = 0.0;
   out_6183278913812428707[276] = 0.0;
   out_6183278913812428707[277] = 0.0;
   out_6183278913812428707[278] = 0.0;
   out_6183278913812428707[279] = 0.0;
   out_6183278913812428707[280] = 0.0;
   out_6183278913812428707[281] = 0.0;
   out_6183278913812428707[282] = 0.0;
   out_6183278913812428707[283] = 0.0;
   out_6183278913812428707[284] = 0.0;
   out_6183278913812428707[285] = 1.0;
   out_6183278913812428707[286] = 0.0;
   out_6183278913812428707[287] = 0.0;
   out_6183278913812428707[288] = 0.0;
   out_6183278913812428707[289] = 0.0;
   out_6183278913812428707[290] = 0.0;
   out_6183278913812428707[291] = 0.0;
   out_6183278913812428707[292] = 0.0;
   out_6183278913812428707[293] = 0.0;
   out_6183278913812428707[294] = 0.0;
   out_6183278913812428707[295] = 0.0;
   out_6183278913812428707[296] = 0.0;
   out_6183278913812428707[297] = 0.0;
   out_6183278913812428707[298] = 0.0;
   out_6183278913812428707[299] = 0.0;
   out_6183278913812428707[300] = 0.0;
   out_6183278913812428707[301] = 0.0;
   out_6183278913812428707[302] = 0.0;
   out_6183278913812428707[303] = 0.0;
   out_6183278913812428707[304] = 1.0;
   out_6183278913812428707[305] = 0.0;
   out_6183278913812428707[306] = 0.0;
   out_6183278913812428707[307] = 0.0;
   out_6183278913812428707[308] = 0.0;
   out_6183278913812428707[309] = 0.0;
   out_6183278913812428707[310] = 0.0;
   out_6183278913812428707[311] = 0.0;
   out_6183278913812428707[312] = 0.0;
   out_6183278913812428707[313] = 0.0;
   out_6183278913812428707[314] = 0.0;
   out_6183278913812428707[315] = 0.0;
   out_6183278913812428707[316] = 0.0;
   out_6183278913812428707[317] = 0.0;
   out_6183278913812428707[318] = 0.0;
   out_6183278913812428707[319] = 0.0;
   out_6183278913812428707[320] = 0.0;
   out_6183278913812428707[321] = 0.0;
   out_6183278913812428707[322] = 0.0;
   out_6183278913812428707[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5605635043029236614) {
   out_5605635043029236614[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5605635043029236614[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5605635043029236614[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5605635043029236614[3] = dt*state[12] + state[3];
   out_5605635043029236614[4] = dt*state[13] + state[4];
   out_5605635043029236614[5] = dt*state[14] + state[5];
   out_5605635043029236614[6] = state[6];
   out_5605635043029236614[7] = state[7];
   out_5605635043029236614[8] = state[8];
   out_5605635043029236614[9] = state[9];
   out_5605635043029236614[10] = state[10];
   out_5605635043029236614[11] = state[11];
   out_5605635043029236614[12] = state[12];
   out_5605635043029236614[13] = state[13];
   out_5605635043029236614[14] = state[14];
   out_5605635043029236614[15] = state[15];
   out_5605635043029236614[16] = state[16];
   out_5605635043029236614[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4411767259227735935) {
   out_4411767259227735935[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4411767259227735935[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4411767259227735935[2] = 0;
   out_4411767259227735935[3] = 0;
   out_4411767259227735935[4] = 0;
   out_4411767259227735935[5] = 0;
   out_4411767259227735935[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4411767259227735935[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4411767259227735935[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4411767259227735935[9] = 0;
   out_4411767259227735935[10] = 0;
   out_4411767259227735935[11] = 0;
   out_4411767259227735935[12] = 0;
   out_4411767259227735935[13] = 0;
   out_4411767259227735935[14] = 0;
   out_4411767259227735935[15] = 0;
   out_4411767259227735935[16] = 0;
   out_4411767259227735935[17] = 0;
   out_4411767259227735935[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4411767259227735935[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4411767259227735935[20] = 0;
   out_4411767259227735935[21] = 0;
   out_4411767259227735935[22] = 0;
   out_4411767259227735935[23] = 0;
   out_4411767259227735935[24] = 0;
   out_4411767259227735935[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4411767259227735935[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4411767259227735935[27] = 0;
   out_4411767259227735935[28] = 0;
   out_4411767259227735935[29] = 0;
   out_4411767259227735935[30] = 0;
   out_4411767259227735935[31] = 0;
   out_4411767259227735935[32] = 0;
   out_4411767259227735935[33] = 0;
   out_4411767259227735935[34] = 0;
   out_4411767259227735935[35] = 0;
   out_4411767259227735935[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4411767259227735935[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4411767259227735935[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4411767259227735935[39] = 0;
   out_4411767259227735935[40] = 0;
   out_4411767259227735935[41] = 0;
   out_4411767259227735935[42] = 0;
   out_4411767259227735935[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4411767259227735935[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4411767259227735935[45] = 0;
   out_4411767259227735935[46] = 0;
   out_4411767259227735935[47] = 0;
   out_4411767259227735935[48] = 0;
   out_4411767259227735935[49] = 0;
   out_4411767259227735935[50] = 0;
   out_4411767259227735935[51] = 0;
   out_4411767259227735935[52] = 0;
   out_4411767259227735935[53] = 0;
   out_4411767259227735935[54] = 0;
   out_4411767259227735935[55] = 0;
   out_4411767259227735935[56] = 0;
   out_4411767259227735935[57] = 1;
   out_4411767259227735935[58] = 0;
   out_4411767259227735935[59] = 0;
   out_4411767259227735935[60] = 0;
   out_4411767259227735935[61] = 0;
   out_4411767259227735935[62] = 0;
   out_4411767259227735935[63] = 0;
   out_4411767259227735935[64] = 0;
   out_4411767259227735935[65] = 0;
   out_4411767259227735935[66] = dt;
   out_4411767259227735935[67] = 0;
   out_4411767259227735935[68] = 0;
   out_4411767259227735935[69] = 0;
   out_4411767259227735935[70] = 0;
   out_4411767259227735935[71] = 0;
   out_4411767259227735935[72] = 0;
   out_4411767259227735935[73] = 0;
   out_4411767259227735935[74] = 0;
   out_4411767259227735935[75] = 0;
   out_4411767259227735935[76] = 1;
   out_4411767259227735935[77] = 0;
   out_4411767259227735935[78] = 0;
   out_4411767259227735935[79] = 0;
   out_4411767259227735935[80] = 0;
   out_4411767259227735935[81] = 0;
   out_4411767259227735935[82] = 0;
   out_4411767259227735935[83] = 0;
   out_4411767259227735935[84] = 0;
   out_4411767259227735935[85] = dt;
   out_4411767259227735935[86] = 0;
   out_4411767259227735935[87] = 0;
   out_4411767259227735935[88] = 0;
   out_4411767259227735935[89] = 0;
   out_4411767259227735935[90] = 0;
   out_4411767259227735935[91] = 0;
   out_4411767259227735935[92] = 0;
   out_4411767259227735935[93] = 0;
   out_4411767259227735935[94] = 0;
   out_4411767259227735935[95] = 1;
   out_4411767259227735935[96] = 0;
   out_4411767259227735935[97] = 0;
   out_4411767259227735935[98] = 0;
   out_4411767259227735935[99] = 0;
   out_4411767259227735935[100] = 0;
   out_4411767259227735935[101] = 0;
   out_4411767259227735935[102] = 0;
   out_4411767259227735935[103] = 0;
   out_4411767259227735935[104] = dt;
   out_4411767259227735935[105] = 0;
   out_4411767259227735935[106] = 0;
   out_4411767259227735935[107] = 0;
   out_4411767259227735935[108] = 0;
   out_4411767259227735935[109] = 0;
   out_4411767259227735935[110] = 0;
   out_4411767259227735935[111] = 0;
   out_4411767259227735935[112] = 0;
   out_4411767259227735935[113] = 0;
   out_4411767259227735935[114] = 1;
   out_4411767259227735935[115] = 0;
   out_4411767259227735935[116] = 0;
   out_4411767259227735935[117] = 0;
   out_4411767259227735935[118] = 0;
   out_4411767259227735935[119] = 0;
   out_4411767259227735935[120] = 0;
   out_4411767259227735935[121] = 0;
   out_4411767259227735935[122] = 0;
   out_4411767259227735935[123] = 0;
   out_4411767259227735935[124] = 0;
   out_4411767259227735935[125] = 0;
   out_4411767259227735935[126] = 0;
   out_4411767259227735935[127] = 0;
   out_4411767259227735935[128] = 0;
   out_4411767259227735935[129] = 0;
   out_4411767259227735935[130] = 0;
   out_4411767259227735935[131] = 0;
   out_4411767259227735935[132] = 0;
   out_4411767259227735935[133] = 1;
   out_4411767259227735935[134] = 0;
   out_4411767259227735935[135] = 0;
   out_4411767259227735935[136] = 0;
   out_4411767259227735935[137] = 0;
   out_4411767259227735935[138] = 0;
   out_4411767259227735935[139] = 0;
   out_4411767259227735935[140] = 0;
   out_4411767259227735935[141] = 0;
   out_4411767259227735935[142] = 0;
   out_4411767259227735935[143] = 0;
   out_4411767259227735935[144] = 0;
   out_4411767259227735935[145] = 0;
   out_4411767259227735935[146] = 0;
   out_4411767259227735935[147] = 0;
   out_4411767259227735935[148] = 0;
   out_4411767259227735935[149] = 0;
   out_4411767259227735935[150] = 0;
   out_4411767259227735935[151] = 0;
   out_4411767259227735935[152] = 1;
   out_4411767259227735935[153] = 0;
   out_4411767259227735935[154] = 0;
   out_4411767259227735935[155] = 0;
   out_4411767259227735935[156] = 0;
   out_4411767259227735935[157] = 0;
   out_4411767259227735935[158] = 0;
   out_4411767259227735935[159] = 0;
   out_4411767259227735935[160] = 0;
   out_4411767259227735935[161] = 0;
   out_4411767259227735935[162] = 0;
   out_4411767259227735935[163] = 0;
   out_4411767259227735935[164] = 0;
   out_4411767259227735935[165] = 0;
   out_4411767259227735935[166] = 0;
   out_4411767259227735935[167] = 0;
   out_4411767259227735935[168] = 0;
   out_4411767259227735935[169] = 0;
   out_4411767259227735935[170] = 0;
   out_4411767259227735935[171] = 1;
   out_4411767259227735935[172] = 0;
   out_4411767259227735935[173] = 0;
   out_4411767259227735935[174] = 0;
   out_4411767259227735935[175] = 0;
   out_4411767259227735935[176] = 0;
   out_4411767259227735935[177] = 0;
   out_4411767259227735935[178] = 0;
   out_4411767259227735935[179] = 0;
   out_4411767259227735935[180] = 0;
   out_4411767259227735935[181] = 0;
   out_4411767259227735935[182] = 0;
   out_4411767259227735935[183] = 0;
   out_4411767259227735935[184] = 0;
   out_4411767259227735935[185] = 0;
   out_4411767259227735935[186] = 0;
   out_4411767259227735935[187] = 0;
   out_4411767259227735935[188] = 0;
   out_4411767259227735935[189] = 0;
   out_4411767259227735935[190] = 1;
   out_4411767259227735935[191] = 0;
   out_4411767259227735935[192] = 0;
   out_4411767259227735935[193] = 0;
   out_4411767259227735935[194] = 0;
   out_4411767259227735935[195] = 0;
   out_4411767259227735935[196] = 0;
   out_4411767259227735935[197] = 0;
   out_4411767259227735935[198] = 0;
   out_4411767259227735935[199] = 0;
   out_4411767259227735935[200] = 0;
   out_4411767259227735935[201] = 0;
   out_4411767259227735935[202] = 0;
   out_4411767259227735935[203] = 0;
   out_4411767259227735935[204] = 0;
   out_4411767259227735935[205] = 0;
   out_4411767259227735935[206] = 0;
   out_4411767259227735935[207] = 0;
   out_4411767259227735935[208] = 0;
   out_4411767259227735935[209] = 1;
   out_4411767259227735935[210] = 0;
   out_4411767259227735935[211] = 0;
   out_4411767259227735935[212] = 0;
   out_4411767259227735935[213] = 0;
   out_4411767259227735935[214] = 0;
   out_4411767259227735935[215] = 0;
   out_4411767259227735935[216] = 0;
   out_4411767259227735935[217] = 0;
   out_4411767259227735935[218] = 0;
   out_4411767259227735935[219] = 0;
   out_4411767259227735935[220] = 0;
   out_4411767259227735935[221] = 0;
   out_4411767259227735935[222] = 0;
   out_4411767259227735935[223] = 0;
   out_4411767259227735935[224] = 0;
   out_4411767259227735935[225] = 0;
   out_4411767259227735935[226] = 0;
   out_4411767259227735935[227] = 0;
   out_4411767259227735935[228] = 1;
   out_4411767259227735935[229] = 0;
   out_4411767259227735935[230] = 0;
   out_4411767259227735935[231] = 0;
   out_4411767259227735935[232] = 0;
   out_4411767259227735935[233] = 0;
   out_4411767259227735935[234] = 0;
   out_4411767259227735935[235] = 0;
   out_4411767259227735935[236] = 0;
   out_4411767259227735935[237] = 0;
   out_4411767259227735935[238] = 0;
   out_4411767259227735935[239] = 0;
   out_4411767259227735935[240] = 0;
   out_4411767259227735935[241] = 0;
   out_4411767259227735935[242] = 0;
   out_4411767259227735935[243] = 0;
   out_4411767259227735935[244] = 0;
   out_4411767259227735935[245] = 0;
   out_4411767259227735935[246] = 0;
   out_4411767259227735935[247] = 1;
   out_4411767259227735935[248] = 0;
   out_4411767259227735935[249] = 0;
   out_4411767259227735935[250] = 0;
   out_4411767259227735935[251] = 0;
   out_4411767259227735935[252] = 0;
   out_4411767259227735935[253] = 0;
   out_4411767259227735935[254] = 0;
   out_4411767259227735935[255] = 0;
   out_4411767259227735935[256] = 0;
   out_4411767259227735935[257] = 0;
   out_4411767259227735935[258] = 0;
   out_4411767259227735935[259] = 0;
   out_4411767259227735935[260] = 0;
   out_4411767259227735935[261] = 0;
   out_4411767259227735935[262] = 0;
   out_4411767259227735935[263] = 0;
   out_4411767259227735935[264] = 0;
   out_4411767259227735935[265] = 0;
   out_4411767259227735935[266] = 1;
   out_4411767259227735935[267] = 0;
   out_4411767259227735935[268] = 0;
   out_4411767259227735935[269] = 0;
   out_4411767259227735935[270] = 0;
   out_4411767259227735935[271] = 0;
   out_4411767259227735935[272] = 0;
   out_4411767259227735935[273] = 0;
   out_4411767259227735935[274] = 0;
   out_4411767259227735935[275] = 0;
   out_4411767259227735935[276] = 0;
   out_4411767259227735935[277] = 0;
   out_4411767259227735935[278] = 0;
   out_4411767259227735935[279] = 0;
   out_4411767259227735935[280] = 0;
   out_4411767259227735935[281] = 0;
   out_4411767259227735935[282] = 0;
   out_4411767259227735935[283] = 0;
   out_4411767259227735935[284] = 0;
   out_4411767259227735935[285] = 1;
   out_4411767259227735935[286] = 0;
   out_4411767259227735935[287] = 0;
   out_4411767259227735935[288] = 0;
   out_4411767259227735935[289] = 0;
   out_4411767259227735935[290] = 0;
   out_4411767259227735935[291] = 0;
   out_4411767259227735935[292] = 0;
   out_4411767259227735935[293] = 0;
   out_4411767259227735935[294] = 0;
   out_4411767259227735935[295] = 0;
   out_4411767259227735935[296] = 0;
   out_4411767259227735935[297] = 0;
   out_4411767259227735935[298] = 0;
   out_4411767259227735935[299] = 0;
   out_4411767259227735935[300] = 0;
   out_4411767259227735935[301] = 0;
   out_4411767259227735935[302] = 0;
   out_4411767259227735935[303] = 0;
   out_4411767259227735935[304] = 1;
   out_4411767259227735935[305] = 0;
   out_4411767259227735935[306] = 0;
   out_4411767259227735935[307] = 0;
   out_4411767259227735935[308] = 0;
   out_4411767259227735935[309] = 0;
   out_4411767259227735935[310] = 0;
   out_4411767259227735935[311] = 0;
   out_4411767259227735935[312] = 0;
   out_4411767259227735935[313] = 0;
   out_4411767259227735935[314] = 0;
   out_4411767259227735935[315] = 0;
   out_4411767259227735935[316] = 0;
   out_4411767259227735935[317] = 0;
   out_4411767259227735935[318] = 0;
   out_4411767259227735935[319] = 0;
   out_4411767259227735935[320] = 0;
   out_4411767259227735935[321] = 0;
   out_4411767259227735935[322] = 0;
   out_4411767259227735935[323] = 1;
}
void h_4(double *state, double *unused, double *out_6739633076318936083) {
   out_6739633076318936083[0] = state[6] + state[9];
   out_6739633076318936083[1] = state[7] + state[10];
   out_6739633076318936083[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1079253889145066561) {
   out_1079253889145066561[0] = 0;
   out_1079253889145066561[1] = 0;
   out_1079253889145066561[2] = 0;
   out_1079253889145066561[3] = 0;
   out_1079253889145066561[4] = 0;
   out_1079253889145066561[5] = 0;
   out_1079253889145066561[6] = 1;
   out_1079253889145066561[7] = 0;
   out_1079253889145066561[8] = 0;
   out_1079253889145066561[9] = 1;
   out_1079253889145066561[10] = 0;
   out_1079253889145066561[11] = 0;
   out_1079253889145066561[12] = 0;
   out_1079253889145066561[13] = 0;
   out_1079253889145066561[14] = 0;
   out_1079253889145066561[15] = 0;
   out_1079253889145066561[16] = 0;
   out_1079253889145066561[17] = 0;
   out_1079253889145066561[18] = 0;
   out_1079253889145066561[19] = 0;
   out_1079253889145066561[20] = 0;
   out_1079253889145066561[21] = 0;
   out_1079253889145066561[22] = 0;
   out_1079253889145066561[23] = 0;
   out_1079253889145066561[24] = 0;
   out_1079253889145066561[25] = 1;
   out_1079253889145066561[26] = 0;
   out_1079253889145066561[27] = 0;
   out_1079253889145066561[28] = 1;
   out_1079253889145066561[29] = 0;
   out_1079253889145066561[30] = 0;
   out_1079253889145066561[31] = 0;
   out_1079253889145066561[32] = 0;
   out_1079253889145066561[33] = 0;
   out_1079253889145066561[34] = 0;
   out_1079253889145066561[35] = 0;
   out_1079253889145066561[36] = 0;
   out_1079253889145066561[37] = 0;
   out_1079253889145066561[38] = 0;
   out_1079253889145066561[39] = 0;
   out_1079253889145066561[40] = 0;
   out_1079253889145066561[41] = 0;
   out_1079253889145066561[42] = 0;
   out_1079253889145066561[43] = 0;
   out_1079253889145066561[44] = 1;
   out_1079253889145066561[45] = 0;
   out_1079253889145066561[46] = 0;
   out_1079253889145066561[47] = 1;
   out_1079253889145066561[48] = 0;
   out_1079253889145066561[49] = 0;
   out_1079253889145066561[50] = 0;
   out_1079253889145066561[51] = 0;
   out_1079253889145066561[52] = 0;
   out_1079253889145066561[53] = 0;
}
void h_10(double *state, double *unused, double *out_2823058610419442451) {
   out_2823058610419442451[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2823058610419442451[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2823058610419442451[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5256119096701839022) {
   out_5256119096701839022[0] = 0;
   out_5256119096701839022[1] = 9.8100000000000005*cos(state[1]);
   out_5256119096701839022[2] = 0;
   out_5256119096701839022[3] = 0;
   out_5256119096701839022[4] = -state[8];
   out_5256119096701839022[5] = state[7];
   out_5256119096701839022[6] = 0;
   out_5256119096701839022[7] = state[5];
   out_5256119096701839022[8] = -state[4];
   out_5256119096701839022[9] = 0;
   out_5256119096701839022[10] = 0;
   out_5256119096701839022[11] = 0;
   out_5256119096701839022[12] = 1;
   out_5256119096701839022[13] = 0;
   out_5256119096701839022[14] = 0;
   out_5256119096701839022[15] = 1;
   out_5256119096701839022[16] = 0;
   out_5256119096701839022[17] = 0;
   out_5256119096701839022[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5256119096701839022[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5256119096701839022[20] = 0;
   out_5256119096701839022[21] = state[8];
   out_5256119096701839022[22] = 0;
   out_5256119096701839022[23] = -state[6];
   out_5256119096701839022[24] = -state[5];
   out_5256119096701839022[25] = 0;
   out_5256119096701839022[26] = state[3];
   out_5256119096701839022[27] = 0;
   out_5256119096701839022[28] = 0;
   out_5256119096701839022[29] = 0;
   out_5256119096701839022[30] = 0;
   out_5256119096701839022[31] = 1;
   out_5256119096701839022[32] = 0;
   out_5256119096701839022[33] = 0;
   out_5256119096701839022[34] = 1;
   out_5256119096701839022[35] = 0;
   out_5256119096701839022[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5256119096701839022[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5256119096701839022[38] = 0;
   out_5256119096701839022[39] = -state[7];
   out_5256119096701839022[40] = state[6];
   out_5256119096701839022[41] = 0;
   out_5256119096701839022[42] = state[4];
   out_5256119096701839022[43] = -state[3];
   out_5256119096701839022[44] = 0;
   out_5256119096701839022[45] = 0;
   out_5256119096701839022[46] = 0;
   out_5256119096701839022[47] = 0;
   out_5256119096701839022[48] = 0;
   out_5256119096701839022[49] = 0;
   out_5256119096701839022[50] = 1;
   out_5256119096701839022[51] = 0;
   out_5256119096701839022[52] = 0;
   out_5256119096701839022[53] = 1;
}
void h_13(double *state, double *unused, double *out_5716291583644732048) {
   out_5716291583644732048[0] = state[3];
   out_5716291583644732048[1] = state[4];
   out_5716291583644732048[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6531377319171634368) {
   out_6531377319171634368[0] = 0;
   out_6531377319171634368[1] = 0;
   out_6531377319171634368[2] = 0;
   out_6531377319171634368[3] = 1;
   out_6531377319171634368[4] = 0;
   out_6531377319171634368[5] = 0;
   out_6531377319171634368[6] = 0;
   out_6531377319171634368[7] = 0;
   out_6531377319171634368[8] = 0;
   out_6531377319171634368[9] = 0;
   out_6531377319171634368[10] = 0;
   out_6531377319171634368[11] = 0;
   out_6531377319171634368[12] = 0;
   out_6531377319171634368[13] = 0;
   out_6531377319171634368[14] = 0;
   out_6531377319171634368[15] = 0;
   out_6531377319171634368[16] = 0;
   out_6531377319171634368[17] = 0;
   out_6531377319171634368[18] = 0;
   out_6531377319171634368[19] = 0;
   out_6531377319171634368[20] = 0;
   out_6531377319171634368[21] = 0;
   out_6531377319171634368[22] = 1;
   out_6531377319171634368[23] = 0;
   out_6531377319171634368[24] = 0;
   out_6531377319171634368[25] = 0;
   out_6531377319171634368[26] = 0;
   out_6531377319171634368[27] = 0;
   out_6531377319171634368[28] = 0;
   out_6531377319171634368[29] = 0;
   out_6531377319171634368[30] = 0;
   out_6531377319171634368[31] = 0;
   out_6531377319171634368[32] = 0;
   out_6531377319171634368[33] = 0;
   out_6531377319171634368[34] = 0;
   out_6531377319171634368[35] = 0;
   out_6531377319171634368[36] = 0;
   out_6531377319171634368[37] = 0;
   out_6531377319171634368[38] = 0;
   out_6531377319171634368[39] = 0;
   out_6531377319171634368[40] = 0;
   out_6531377319171634368[41] = 1;
   out_6531377319171634368[42] = 0;
   out_6531377319171634368[43] = 0;
   out_6531377319171634368[44] = 0;
   out_6531377319171634368[45] = 0;
   out_6531377319171634368[46] = 0;
   out_6531377319171634368[47] = 0;
   out_6531377319171634368[48] = 0;
   out_6531377319171634368[49] = 0;
   out_6531377319171634368[50] = 0;
   out_6531377319171634368[51] = 0;
   out_6531377319171634368[52] = 0;
   out_6531377319171634368[53] = 0;
}
void h_14(double *state, double *unused, double *out_570181306308659585) {
   out_570181306308659585[0] = state[6];
   out_570181306308659585[1] = state[7];
   out_570181306308659585[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2883986967194417968) {
   out_2883986967194417968[0] = 0;
   out_2883986967194417968[1] = 0;
   out_2883986967194417968[2] = 0;
   out_2883986967194417968[3] = 0;
   out_2883986967194417968[4] = 0;
   out_2883986967194417968[5] = 0;
   out_2883986967194417968[6] = 1;
   out_2883986967194417968[7] = 0;
   out_2883986967194417968[8] = 0;
   out_2883986967194417968[9] = 0;
   out_2883986967194417968[10] = 0;
   out_2883986967194417968[11] = 0;
   out_2883986967194417968[12] = 0;
   out_2883986967194417968[13] = 0;
   out_2883986967194417968[14] = 0;
   out_2883986967194417968[15] = 0;
   out_2883986967194417968[16] = 0;
   out_2883986967194417968[17] = 0;
   out_2883986967194417968[18] = 0;
   out_2883986967194417968[19] = 0;
   out_2883986967194417968[20] = 0;
   out_2883986967194417968[21] = 0;
   out_2883986967194417968[22] = 0;
   out_2883986967194417968[23] = 0;
   out_2883986967194417968[24] = 0;
   out_2883986967194417968[25] = 1;
   out_2883986967194417968[26] = 0;
   out_2883986967194417968[27] = 0;
   out_2883986967194417968[28] = 0;
   out_2883986967194417968[29] = 0;
   out_2883986967194417968[30] = 0;
   out_2883986967194417968[31] = 0;
   out_2883986967194417968[32] = 0;
   out_2883986967194417968[33] = 0;
   out_2883986967194417968[34] = 0;
   out_2883986967194417968[35] = 0;
   out_2883986967194417968[36] = 0;
   out_2883986967194417968[37] = 0;
   out_2883986967194417968[38] = 0;
   out_2883986967194417968[39] = 0;
   out_2883986967194417968[40] = 0;
   out_2883986967194417968[41] = 0;
   out_2883986967194417968[42] = 0;
   out_2883986967194417968[43] = 0;
   out_2883986967194417968[44] = 1;
   out_2883986967194417968[45] = 0;
   out_2883986967194417968[46] = 0;
   out_2883986967194417968[47] = 0;
   out_2883986967194417968[48] = 0;
   out_2883986967194417968[49] = 0;
   out_2883986967194417968[50] = 0;
   out_2883986967194417968[51] = 0;
   out_2883986967194417968[52] = 0;
   out_2883986967194417968[53] = 0;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_4997991864758665122) {
  err_fun(nom_x, delta_x, out_4997991864758665122);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8052948686458907822) {
  inv_err_fun(nom_x, true_x, out_8052948686458907822);
}
void pose_H_mod_fun(double *state, double *out_6183278913812428707) {
  H_mod_fun(state, out_6183278913812428707);
}
void pose_f_fun(double *state, double dt, double *out_5605635043029236614) {
  f_fun(state,  dt, out_5605635043029236614);
}
void pose_F_fun(double *state, double dt, double *out_4411767259227735935) {
  F_fun(state,  dt, out_4411767259227735935);
}
void pose_h_4(double *state, double *unused, double *out_6739633076318936083) {
  h_4(state, unused, out_6739633076318936083);
}
void pose_H_4(double *state, double *unused, double *out_1079253889145066561) {
  H_4(state, unused, out_1079253889145066561);
}
void pose_h_10(double *state, double *unused, double *out_2823058610419442451) {
  h_10(state, unused, out_2823058610419442451);
}
void pose_H_10(double *state, double *unused, double *out_5256119096701839022) {
  H_10(state, unused, out_5256119096701839022);
}
void pose_h_13(double *state, double *unused, double *out_5716291583644732048) {
  h_13(state, unused, out_5716291583644732048);
}
void pose_H_13(double *state, double *unused, double *out_6531377319171634368) {
  H_13(state, unused, out_6531377319171634368);
}
void pose_h_14(double *state, double *unused, double *out_570181306308659585) {
  h_14(state, unused, out_570181306308659585);
}
void pose_H_14(double *state, double *unused, double *out_2883986967194417968) {
  H_14(state, unused, out_2883986967194417968);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
