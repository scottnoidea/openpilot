#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4997991864758665122);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8052948686458907822);
void pose_H_mod_fun(double *state, double *out_6183278913812428707);
void pose_f_fun(double *state, double dt, double *out_5605635043029236614);
void pose_F_fun(double *state, double dt, double *out_4411767259227735935);
void pose_h_4(double *state, double *unused, double *out_6739633076318936083);
void pose_H_4(double *state, double *unused, double *out_1079253889145066561);
void pose_h_10(double *state, double *unused, double *out_2823058610419442451);
void pose_H_10(double *state, double *unused, double *out_5256119096701839022);
void pose_h_13(double *state, double *unused, double *out_5716291583644732048);
void pose_H_13(double *state, double *unused, double *out_6531377319171634368);
void pose_h_14(double *state, double *unused, double *out_570181306308659585);
void pose_H_14(double *state, double *unused, double *out_2883986967194417968);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}