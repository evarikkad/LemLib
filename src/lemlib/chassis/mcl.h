#pragma once
#include "lemlib/chassis/positionedDistance.hpp"

void mclInit(int particle_count, double x, double y, double spread_in);
void mclPredict(double delta_x, double delta_y, double delta_heading_deg);
bool mclCorrect(double heading_deg, const lemlib::MclReading* readings, int reading_count, double field_half_size,
                double extra_sigma_in, double shift_x = 0, double shift_y = 0);
void mclEstimate(double& x, double& y, double& spread_x, double& spread_y);
void mclNudge(float& x, float& y, double est_x, double est_y, double spread_x, double spread_y);
void mclSeed(unsigned int seed);