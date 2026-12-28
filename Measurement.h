#pragma once

/*
MEASUREMENT LIBRARY
===================
v0.1

by Bryan Shortall
EngineerShorty@email.com

This library allows you to treat measurement data as measurements.
Operators have been properly overloaded to avoid incorrect combinations.
For example, measurements can only be added/subtracted from the same types of measurements.
Trying to add a Length to a Speed will cause a compile-time error.

Additionally, when measurements are multiplied or divided, they properly change types.
For example, dividing a Length by TimeDuration will give the answer as a Speed value.

MEASUREMENTS
------------

TimeDuration - SECOND, MINUTE, HOUR, DAY, WEEK, YEAR, MILLISECOND, MICROSECOND, NANOSECOND
Length - m, cm, mm, um, km, in, ft, yd, mi
Area - m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare


*/

#include "Angle.h"
class Duration;
class Length;
class Area;
class Volume;
class Speed;
class Acceleration;
class Mass;
class Force;
class Pressure;
class Energy;
class Power;
class Density;
class Temperature;
class Voltage;
class Current;
class Capacitance;
class Resistance;
class RotationSpeed;
class Torque;

namespace UNITS {

	enum TimeUnits { s, min, hr, day, week, yr, ms, us, ns };
	enum LengthUnits { m, cm, mm, um, km, in, ft, yd, mi };
	enum AreaUnits { m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare };
	enum VolumeUnits { m3, cm3, mm3, km3, L, mL, in3, ft3, yd3, mi3, tsp, tbsp, cup, pint, quart, gallon, barrel };
	enum SpeedUnits { m_s, kph, mph, ft_s };
	enum AccelerationUnits { m_s2, kph_s, mph_s, ft_s2, G };
	enum MassUnits { gram, kg, lb, oz, tonne, ton };
	enum ForceUnits { N, lbf };
	enum PressureUnits { Pa, kPa, MPa, psi, mmHg, inH2O, bar, atm };
	enum EnergyUnits { J, kJ, MJ, kWh, hph, BTU, cal, kCal };
	enum PowerUnits { W, kW, MW, mW, hp, BTU_h };
	enum DensityUnits { kg_m3, g_cm3, lb_gal };
	enum TemperatureUnits { C, K, F, R };
	enum VoltageUnits { V, mV, kV, MV };
	enum CurrentUnits { A, mA, kA, MA };
	enum CapacitanceUnits { Farad, uF, mF, nF, pF };
	enum ResistanceUnits { Ohm, mOhm, kOhm, MOhm };
	enum RotationSpeedUnits { rpm, rev_s, rad_s, deg_s };
	enum TorqueUnits { Nm, inlb, ftlb };

}


struct YR_DAY_HR_MIN_SEC {
	int years;
	int days;
	int hours;
	int minutes;
	double seconds;
};

class Duration {
	//s, min, hr, day, week, yr, ms, us, ns
public:
	Duration() {
		time_in_s = 0;
	}
	Duration(double val, UNITS::TimeUnits units) {
		set(val, units);
	}
	//s, min, hr, day, week, yr, ms, us, ns
	void set(double val, UNITS::TimeUnits units) {
		//SECOND, MINUTE, HOUR, DAY, WEEK, YEAR, MILLISECOND, MICROSECOND, NANOSECOND
		switch (units) {
		case UNITS::s:
			time_in_s = value;
			break;
		case UNITS::min:
			time_in_s = value * 60;
			break;
		case UNITS::hr:
			time_in_s = value * 3600;
			break;
		case UNITS::day:
			time_in_s = value * (3600 * 24);
			break;
		case UNITS::week:
			time_in_s = value * (3600 * 24 * 7);
			break;
		case UNITS::yr:
			time_in_s = value * (3600 * 24 * 365.25);
			break;
		case UNITS::ms:
			time_in_s = value / 1000;
			break;
		case UNITS::us:
			time_in_s = value / 1000000;
			break;
		case UNITS::ns:
			time_in_s = value / 1000000000;
			break;
		}
	}
	//s, min, hr, day, week, yr, ms, us, ns
	double value(UNITS::TimeUnits units) {
		switch (units) {
		case UNITS::s:
			return time_in_s;
		case UNITS::min:
			return time_in_s / 60;
			break;
		case UNITS::hr:
			return time_in_s / 3600;
			break;
		case UNITS::day:
			return time_in_s / (3600 * 24);
			break;
		case UNITS::week:
			return time_in_s / (3600 * 24 * 7);
			break;
		case UNITS::yr:
			return time_in_s / (3600 * 24 * 365.25);
			break;
		case UNITS::ms:
			return time_in_s * 1000;
			break;
		case UNITS::us:
			return time_in_s * 1000000;
			break;
		case UNITS::ns:
			return time_in_s * 1000000000;
			break;
		}
	}
	YR_DAY_HR_MIN_SEC yr_day_hr_min_sec() {
		YR_DAY_HR_MIN_SEC output;
		double Remainder = time_in_s;
		Duration year(1, UNITS::yr);
		output.years = Remainder / year.time_in_s;
		Remainder = Remainder - year.time_in_s * output.years;
		Duration day(1, UNITS::day);
		output.days = Remainder / day.time_in_s;
		Remainder = Remainder - day.time_in_s * output.days;
		Duration hour(1, UNITS::hr);
		output.hours = Remainder / hour.time_in_s;
		Remainder = Remainder - hour.time_in_s * output.hours;
		Duration minute(1, UNITS::min);
		output.minutes = Remainder / minute.time_in_s;
		Remainder = Remainder - minute.time_in_s * output.minutes;
		output.seconds = Remainder;
		return output;
	}
	Duration operator+ (Duration time) {
		return Duration(value(UNITS::s) + time.value(UNITS::s), UNITS::s);
	}
	Duration operator- (Duration time) {
		return Duration(value(UNITS::s) - time.value(UNITS::s), UNITS::s);
	}
	Duration operator* (double val) {
		return Duration(value(UNITS::s) * val, UNITS::s);
	}
	Duration operator/ (double val) {
		return Duration(value(UNITS::s) / val, UNITS::s);
	}
	double operator/ (Duration time) {
		return (value(UNITS::s) / time.value(UNITS::s));
	}
	bool operator> (Duration time) {
		return (value(UNITS::s) > time.value(UNITS::s));
	}
	bool operator>= (Duration time) {
		return (value(UNITS::s) >= time.value(UNITS::s));
	}
	bool operator< (Duration time) {
		return (value(UNITS::s) < time.value(UNITS::s));
	}
	bool operator<= (Duration time) {
		return (value(UNITS::s) <= time.value(UNITS::s));
	}
	bool operator== (Duration time) {
		return (value(UNITS::s) == time.value(UNITS::s));
	}
	bool operator!= (Duration time) {
		return (value(UNITS::s) != time.value(UNITS::s));
	}
	void operator= (Duration time) {
		time_in_s = time.value(UNITS::s);
	}
	void operator+= (Duration time) {
		time_in_s += time.value(UNITS::s);
	}
	void operator-= (Duration time) {
		time_in_s -= time.value(UNITS::s);
	}

protected:
	double time_in_s;
};

	//m, cm, mm, um, km, in, ft, yd, mi
class Length {
public:
	Length() {
		length_in_m = 0;
	}
	//m, cm, mm, um, km, in, ft, yd, mi
	Length(double val, UNITS::LengthUnits units) {
		set(val, units);
	}
	//m, cm, mm, um, km, in, ft, yd, mi
	void set(double val, UNITS::LengthUnits units) {
		switch (units) {
		case UNITS::m:
			length_in_m = value;
			break;
		case UNITS::cm:
			length_in_m = value / 100;
			break;
		case UNITS::mm:
			length_in_m = value / 1000;
			break;
		case UNITS::um:
			length_in_m = value / 1000000;
			break;
		case UNITS::km:
			length_in_m = value * 1000;
			break;
		case UNITS::in:
			set(value / 25.4, UNITS::mm);
			break;
		case UNITS::ft:
			set(value * 12, UNITS::in);
			break;
		case UNITS::mi:
			set(value * 5280, UNITS::ft);
			break;
		case UNITS::yd:
			set(value * 3, UNITS::ft);
			break;
		}
	}
	//m, cm, mm, um, km, in, ft, yd, mi
	double value(UNITS::LengthUnits units) {
		switch (units) {
		case UNITS::m:
			return length_in_m;
			break;
		case UNITS::cm:
			return (length_in_m * 100);
			break;
		case UNITS::mm:
			return (length_in_m * 1000);
			break;
		case UNITS::um:
			return (length_in_m * 1000000);
			break;
		case UNITS::km:
			return (length_in_m / 1000);
			break;
		case UNITS::in:
			return value(UNITS::mm) / 25.4;
			break;
		case UNITS::ft:
			return value(UNITS::in) / 12;
			break;
		case UNITS::mi:
			return value(UNITS::ft) / 5280;
			break;
		case UNITS::yd:
			return value(UNITS::ft) / 3;
			break;
		}

	}
	Length operator+ (Length length) {
		return Length(value(UNITS::m) + length.value(UNITS::m), UNITS::m);
	}
	Length operator- (Length length) {
		return Length(value(UNITS::m) - length.value(UNITS::m), UNITS::m);
	}
	Length operator/ (double val) {
		return Length(value(UNITS::m) / val, UNITS::m);
	}
	Length operator* (double val) {
		return Length(value(UNITS::m) * val, UNITS::m);
	}
	Area operator* (Length length) {
		return Area(value(UNITS::m) * length.value(UNITS::m), UNITS::m2);
	}
	Volume operator* (Area area) {
		return Volume(value(UNITS::m) * area.value(UNITS::m2), UNITS::m3);
	}
	Energy operator* (Force f) {
		return Energy(value(UNITS::m) * f.value(UNITS::N), UNITS::J);
	}
	double operator/ (Length length) {
		return (value(UNITS::m) / length.value(UNITS::m));
	}
	Speed operator/ (Duration time) {
		double meters = value(UNITS::m);
		double secs = time.value(UNITS::s);
		return Speed(meters / secs, UNITS::m_s);
	}
	bool operator> (Length length) {
		return (value(UNITS::m) > length.value(UNITS::m));
	}
	bool operator>= (Length length) {
		return (value(UNITS::m) >= length.value(UNITS::m));
	}
	bool operator< (Length length) {
		return (value(UNITS::m) < length.value(UNITS::m));
	}
	bool operator<= (Length length) {
		return (value(UNITS::m) <= length.value(UNITS::m));
	}
	bool operator== (Length length) {
		return (value(UNITS::m) == length.value(UNITS::m));
	}
	bool operator!= (Length length) {
		return (value(UNITS::m) != length.value(UNITS::m));
	}
	void operator= (Length length) {
		length_in_m = length.value(UNITS::m);
	}
	void operator+= (Length length) {
		length_in_m += length.value(UNITS::m);
	}
	void operator-= (Length length) {
		length_in_m += length.value(UNITS::m);
	}
	bool operator++() {
		return (value(UNITS::m) > 0);
	}
	bool operator--() {
		return (value(UNITS::m) < 0);
	}
protected:
	double length_in_m;
};

class Area {
	//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
public:
	Area() {
		area_in_m2 = 0;
	}
	//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
	Area(double val, UNITS::AreaUnits units) {
		set(val, units);
	}
	//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
	void set(double val, UNITS::AreaUnits units) {
		//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
		//store as m^2
		switch (units) {
		case UNITS::m2:
			area_in_m2 = value;
			break;
		case UNITS::cm2:
			area_in_m2 = value / (100.0 * 100.0);
			break;
		case UNITS::mm2:
			area_in_m2 = value / 1000000.0;
			break;
		case UNITS::um2:
			area_in_m2 = value / 1000000000.0;
			break;
		case UNITS::km2:
			area_in_m2 = value * 1000000.0;
			break;
		case UNITS::in2:
			area_in_m2 = value * .00064516;
			break;
		case UNITS::ft2:
			area_in_m2 = value * .00064516 * 144;
			break;
		case UNITS::yd2:
			area_in_m2 = value * .00064516 * 144 * 9;
			break;
		case UNITS::mi2:
			area_in_m2 = value * .00064516 * 144 * 5280 * 5280;
			break;
		case UNITS::acre:
			area_in_m2 = value * .00064516 * 144 * 43560.0;
			break;
		case UNITS::hectare:
			area_in_m2 = 10000.0 * value;
			break;
		}
	}
	//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
	double value(UNITS::AreaUnits units) {
		//m2, cm2, mm2, um2, km2, in2, ft2, yd2, mi2, acre, hectare
		//convert from m2
		switch (units) {
		case UNITS::m2:
			return area_in_m2;
			break;
		case UNITS::cm2:
			return area_in_m2 * (100.0 * 100.0);
			break;
		case UNITS::mm2:
			return area_in_m2 * 1000000.0;
			break;
		case UNITS::um2:
			return area_in_m2 * 1000000000.0;
			break;
		case UNITS::km2:
			return area_in_m2 / 1000000.0;
			break;
		case UNITS::in2:
			return area_in_m2 / .00064516;
			break;
		case UNITS::ft2:
			return area_in_m2 / (.00064516 * 144);
			break;
		case UNITS::yd2:
			return area_in_m2 / (.00064516 * 144 * 9);
			break;
		case UNITS::mi2:
			return area_in_m2 / (.00064516 * 144 * 5280 * 5280);
			break;
		case UNITS::acre:
			return area_in_m2 / (.00064516 * 144 * 43560.0);
			break;
		case UNITS::hectare:
			return area_in_m2 / 10000.0;
			break;
		}
	}
	Area operator+ (Area area) {
		return Area(value(UNITS::m2) + area.value(UNITS::m2), UNITS::m2);
	}
	Area operator- (Area area) {
		return Area(value(UNITS::m2) - area.value(UNITS::m2), UNITS::m2);
	}
	Area operator* (double val) {
		return Area(value(UNITS::m2) * val, UNITS::m2);
	}
	Area operator/ (double val) {
		return Area(value(UNITS::m2) / val, UNITS::m2);
	}
	Volume operator* (Length length) {
		return Volume(value(UNITS::m2) * length.value(UNITS::m), UNITS::m3);
	}
	Length operator/ (Length length) {
		return Length(value(UNITS::m2) / length.value(UNITS::m), UNITS::m);
	}
	double operator/ (Area area) {
		return (value(UNITS::m2) / area.value(UNITS::m2));
	}
	bool operator> (Area area) {
		return (value(UNITS::m2) > area.value(UNITS::m2));
	}
	bool operator>= (Area area) {
		return (value(UNITS::m2) >= area.value(UNITS::m2));
	}
	bool operator< (Area area) {
		return (value(UNITS::m2) < area.value(UNITS::m2));
	}
	bool operator<= (Area area) {
		return (value(UNITS::m2) <= area.value(UNITS::m2));
	}
	bool operator== (Area area) {
		return (value(UNITS::m2) == area.value(UNITS::m2));
	}
	bool operator!= (Area area) {
		return (value(UNITS::m2) != area.value(UNITS::m2));
	}
protected:
	double area_in_m2;
};

class Volume {
	//m3, cm3, mm3, km3, L, mL, in3, ft3, yd3, mi3, tsp, tbsp, cup, pint, quart, gallon, barrel
public:
	Volume() {
		volume_in_L = 0;
	}
	//m3, cm3, mm3, km3, L, mL, in3, ft3, yd3, mi3, tsp, tbsp, cup, pint, quart, gallon, barrel
	Volume(double val, UNITS::VolumeUnits units) {
		set(val, units);
	}
	//m3, cm3, mm3, km3, L, mL, in3, ft3, yd3, mi3, tsp, tbsp, cup, pint, quart, gallon, barrel
	void set(double val, UNITS::VolumeUnits units) {
		switch (units) {
		case UNITS::m3:
			volume_in_L = value * 1000.0;
			break;
		case UNITS::cm3:
			volume_in_L = value / 1000.0;
			break;
		case UNITS::mm3:
			volume_in_L = value / 1000000.0;
			break;
		case UNITS::km3:
			volume_in_L = value * 1000000.0;
			break;
		case UNITS::L:
			volume_in_L = value;
			break;
		case UNITS::mL:
			volume_in_L = value / 1000.0;
			break;
		case UNITS::in3:
			volume_in_L = value / 61.023744;
			break;
		case UNITS::ft3:
			set(value * 1728, UNITS::in3);
			break;
		case UNITS::yd3:
			set(value * 15552, UNITS::in3);
			break;
		case UNITS::mi3:
			set(value * 254358061056000, UNITS::in3);
			break;
		case UNITS::tsp:
			set(value / 96, UNITS::pint);
			break;
		case UNITS::tbsp:
			set(value / 32, UNITS::pint);
			break;
		case UNITS::cup:
			set(value / 2, UNITS::pint);
			break;
		case UNITS::pint:
			volume_in_L = value * .473176473;
			break;
		case UNITS::quart:
			set(value * 2, UNITS::pint);
			break;
		case UNITS::gallon:
			set(value * 8, UNITS::pint);
			break;
		case UNITS::barrel:
			set(value * 31.5, UNITS::gallon);
			break;
		}
	}
	//m3, cm3, mm3, km3, L, mL, in3, ft3, yd3, mi3, tsp, tbsp, cup, pint, quart, gallon, barrel
	double value(UNITS::VolumeUnits units) {
		switch (units) {
		case UNITS::m3:
			return volume_in_L / 1000.0;
			break;
		case UNITS::cm3:
			return volume_in_L * 1000.0;
			break;
		case UNITS::mm3:
			return volume_in_L * 1000000.0;
			break;
		case UNITS::km3:
			return volume_in_L / 1000000.0;
			break;
		case UNITS::L:
			return volume_in_L;
			break;
		case UNITS::mL:
			return volume_in_L * 1000.0;
			break;
		case UNITS::in3:
			return volume_in_L * 61.023744;
			break;
		case UNITS::ft3:
			return value(UNITS::in3) / 1728;
			break;
		case UNITS::yd3:
			return value(UNITS::in3) / 15552;
			break;
		case UNITS::mi3:
			return value(UNITS::in3) / 254358061056000.0;
			break;
		case UNITS::tsp:
			return value(UNITS::pint) * 96;
			break;
		case UNITS::tbsp:
			return value(UNITS::pint) * 32;
			break;
		case UNITS::cup:
			return value(UNITS::pint) * 2;
			break;
		case UNITS::pint:
			return volume_in_L / .473176473;
			break;
		case UNITS::quart:
			return value(UNITS::pint) / 2;
			break;
		case UNITS::gallon:
			return value(UNITS::pint) / 8;
			break;
		case UNITS::barrel:
			return value(UNITS::pint) / 31.5;
			break;
		}
	}
	Volume operator+ (Volume volume) {
		return Volume(value(UNITS::L) + volume.value(UNITS::L), UNITS::L);
	}
	Volume operator- (Volume volume) {
		return Volume(value(UNITS::L) - volume.value(UNITS::L), UNITS::L);
	}
	Volume operator* (double factor) {
		return Volume(value(UNITS::L) * factor, UNITS::L);
	}
	Volume operator/ (double factor) {
		return Volume(value(UNITS::L) / factor, UNITS::L);
	}
	Area operator/ (Length length) {
		return Area(value(UNITS::L) / length.value(UNITS::m), UNITS::m2);
	}
	Length operator/ (Area area) {
		return Length(value(UNITS::L) / area.value(UNITS::m2), UNITS::m);
	}
	bool operator> (Volume vol) {
		return (value(UNITS::m3) > vol.value(UNITS::m3));
	}
	bool operator>= (Volume vol) {
		return (value(UNITS::m3) >= vol.value(UNITS::m3));
	}
	bool operator< (Volume vol) {
		return (value(UNITS::m3) < vol.value(UNITS::m3));
	}
	bool operator<= (Volume vol) {
		return (value(UNITS::m3) <= vol.value(UNITS::m3));
	}
	bool operator== (Volume vol) {
		return (value(UNITS::m3) == vol.value(UNITS::m3));
	}
	bool operator!= (Volume vol) {
		return (value(UNITS::m3) != vol.value(UNITS::m3));
	}
protected:
	double volume_in_L;
};

class Speed {
	//m_s, kph, mph, ft_s, G
public:
	Speed() {
		speed_in_m_s = 0;
	}
	//m_s, kph, mph, ft_s, G
	Speed(double val, UNITS::SpeedUnits units) {
		set(val, units);
	}
	//m_s, kph, mph, ft_s, G
	void set(double val, UNITS::SpeedUnits units) {
		switch (units) {
		case UNITS::m_s:
			speed_in_m_s = value;
			break;
		case UNITS::kph:
		{
			double metersPerHour = value * 1000;
			double metersPerSecond = metersPerHour / 3600;
			speed_in_m_s = metersPerSecond;
		}
		break;
		case UNITS::mph:
		{
			Length distanceInHr(value, UNITS::mi);
			double MetersPerHour = distanceInHr.value(UNITS::m);
			double MetersPerSecond = MetersPerHour / 3600;
			speed_in_m_s = MetersPerSecond;
		}
		break;
		case UNITS::ft_s:
		{
			Length distanceInSecond(value, UNITS::ft);
			speed_in_m_s = distanceInSecond.value(UNITS::m);
		}
		break;
		}
	}
	//m_s, kph, mph, ft_s, G
	double value(UNITS::SpeedUnits units) {
		switch (units) {
		case UNITS::m_s:
			return speed_in_m_s;
			break;
		case UNITS::kph:
			return speed_in_m_s * 3600 / 1000;
			break;
		case UNITS::mph:
		{
			Length distanceInHr(speed_in_m_s * 3600, UNITS::m);
			return distanceInHr.value(UNITS::mi);
		}
		break;
		case UNITS::ft_s:
		{
			Length distanceInSecond(speed_in_m_s, UNITS::m);
			return distanceInSecond.value(UNITS::ft);
		}
		break;
		}
	}
	Speed operator+ (Speed speed) {
		return Speed(value(UNITS::m_s) + speed.value(UNITS::m_s), UNITS::m_s);
	}
	Speed operator- (Speed speed) {
		return Speed(value(UNITS::m_s) - speed.value(UNITS::m_s), UNITS::m_s);
	}
	Acceleration operator/ (Duration time) {
		return Acceleration(value(UNITS::m_s) / time.value(UNITS::s), UNITS::m_s2);
	}
	Length operator* (Duration time) {
		return Length(value(UNITS::m_s) * time.value(UNITS::s), UNITS::m);
	}
	Speed operator* (double val) {
		return Speed(value(UNITS::m_s) * val, UNITS::m_s);
	}
	Speed operator/ (double val) {
		return Speed(value(UNITS::m_s) / val, UNITS::m_s);
	}
	bool operator> (Speed speed) {
		return (value(UNITS::m_s) > speed.value(UNITS::m_s));
	}
	bool operator>= (Speed speed) {
		return (value(UNITS::m_s) >= speed.value(UNITS::m_s));
	}
	bool operator< (Speed speed) {
		return (value(UNITS::m_s) < speed.value(UNITS::m_s));
	}
	bool operator<= (Speed speed) {
		return (value(UNITS::m_s) <= speed.value(UNITS::m_s));
	}
	bool operator== (Speed speed) {
		return (value(UNITS::m_s) == speed.value(UNITS::m_s));
	}
	bool operator!= (Speed speed) {
		return (value(UNITS::m_s) != speed.value(UNITS::m_s));
	}
	bool operator++ () {
		return (value(UNITS::m_s) > 0);
	}
	bool operator-- () {
		return (value(UNITS::m_s) < 0);
	}
protected:
	double speed_in_m_s;
};

class Acceleration {
	// m_s2, kph_s, mph_s, ft_s2, G
public:
	Acceleration() {
		acceleration_in_m_s2 = 0;
	}
	// m_s2, kph_s, mph_s, ft_s2, G
	Acceleration(double value, UNITS::AccelerationUnits units) {
		set(value, units);
	}
	// m_s2, kph_s, mph_s, ft_s2, G
	void set(double value, UNITS::AccelerationUnits units) {
		switch (units) {
		case UNITS::m_s2:
			acceleration_in_m_s2 = value;
			break;
		case UNITS::kph_s:
		{
			Speed increasePerSecond(value, UNITS::kph);
			acceleration_in_m_s2 = increasePerSecond.value(UNITS::m_s);
		}	break;
		case UNITS::mph_s:
		{
			Speed increasePerSecond(value, UNITS::mph);
			acceleration_in_m_s2 = increasePerSecond.value(UNITS::m_s);
		}	break;
		case UNITS::ft_s2:
			acceleration_in_m_s2 = value * .3048;
			break;
		case UNITS::G:
			acceleration_in_m_s2 = value * 9.80665;
			break;
		}
	}
	// m_s2, kph_s, mph_s, ft_s2, G
	double value(UNITS::AccelerationUnits units) {
		switch (units) {
		case UNITS::m_s2:
			return acceleration_in_m_s2;
			break;
		case UNITS::kph_s:
		{
			Speed increasePerSecond(acceleration_in_m_s2, UNITS::m_s);
			return increasePerSecond.value(UNITS::kph);
		}	break;
		case UNITS::mph_s:
		{
			Speed incPerSecond(acceleration_in_m_s2, UNITS::m_s);
			return incPerSecond.value(UNITS::mph);
		}	break;
		case UNITS::ft_s2:
			return acceleration_in_m_s2 / .3048;
			break;
		case UNITS::G:
			return acceleration_in_m_s2 / 9.80665;
			break;
		}
	}
	Acceleration operator+ (Acceleration accel) {
		return Acceleration(value(UNITS::m_s2) + accel.value(UNITS::m_s2), UNITS::m_s2);
	}
	Acceleration operator- (Acceleration accel) {
		return Acceleration(value(UNITS::m_s2) - accel.value(UNITS::m_s2), UNITS::m_s2);
	}
	Acceleration operator* (double val) {
		return Acceleration(value(UNITS::m_s2) * val, UNITS::m_s2);
	}
	Acceleration operator/ (double val) {
		return Acceleration(value(UNITS::m_s2) / val, UNITS::m_s2);
	}
	Speed operator* (Duration time) {
		return Speed(value(UNITS::m_s2) * time.value(UNITS::s), UNITS::m_s);
	}
	Force operator* (Mass mass) {
		return Force(value(UNITS::m_s2) * mass.value(UNITS::kg), UNITS::N);
	}
	bool operator> (Acceleration accel) {
		return (value(UNITS::m_s2) > accel.value(UNITS::m_s2));
	}
	bool operator>= (Acceleration accel) {
		return (value(UNITS::m_s2) >= accel.value(UNITS::m_s2));
	}
	bool operator< (Acceleration accel) {
		return (value(UNITS::m_s2) < accel.value(UNITS::m_s2));
	}
	bool operator<= (Acceleration accel) {
		return (value(UNITS::m_s2) <= accel.value(UNITS::m_s2));
	}
	bool operator== (Acceleration accel) {
		return (value(UNITS::m_s2) == accel.value(UNITS::m_s2));
	}
	bool operator!= (Acceleration accel) {
		return (value(UNITS::m_s2) != accel.value(UNITS::m_s2));
	}
	bool operator++() {
		return (value(UNITS::m_s2) > 0);
	}
	bool operator--() {
		return (value(UNITS::m_s2) < 0);
	}
protected:
	double acceleration_in_m_s2;
};

class Mass {
	//gram, kg, lb, oz, tonne, ton
public:
	Mass() {
		mass_in_kg = 0;
	}
	//gram, kg, lb, oz, tonne, ton
	Mass(double value, UNITS::MassUnits units) {
		set(value, units);
	}
	//gram, kg, lb, oz, tonne, ton
	void set(double value, UNITS::MassUnits units) {
		switch (units) {
		case UNITS::gram:
			mass_in_kg = value / 1000;
			break;
		case UNITS::kg:
			mass_in_kg = value;
			break;
		case UNITS::lb:
			mass_in_kg = value * .45359237;
			break;
		case UNITS::oz:
			set(value / 16, UNITS::lb);
			break;
		case UNITS::tonne:
			mass_in_kg = value * 1000;
			break;
		case UNITS::ton:
			set(2000, UNITS::lb);
			break;
		}
	}
	//gram, kg, lb, oz, tonne, ton
	double value(UNITS::MassUnits units) {
		switch (units) {
		case UNITS::gram:
			return mass_in_kg * 1000;
			break;
		case UNITS::kg:
			return mass_in_kg;
			break;
		case UNITS::lb:
			return mass_in_kg / .45359237;
			break;
		case UNITS::oz:
			return value(UNITS::lb) * 16;
			break;
		case UNITS::tonne:
			return mass_in_kg * 1000;
			break;
		case UNITS::ton:
			return value(UNITS::lb) * 2000;
			break;
		}
	}
	Mass operator+ (Mass mass) {
		return Mass(value(UNITS::kg) + mass.value(UNITS::kg), UNITS::kg);
	}
	Mass operator- (Mass mass) {
		return Mass(value(UNITS::kg) - mass.value(UNITS::kg), UNITS::kg);
	}
	Mass operator* (double val) {
		return Mass(value(UNITS::kg) * val, UNITS::kg);
	}
	Mass operator/ (double val) {
		return Mass(value(UNITS::kg) / val, UNITS::kg);
	}
	Force operator* (Acceleration accel) {
		return Force(value(UNITS::kg) * accel.value(UNITS::m_s2), UNITS::N);
	}
	Density operator/ (Volume vol) {
		return Density(value(UNITS::kg) / vol.value(UNITS::m3), UNITS::kg_m3);
	}
	bool operator> (Mass mass) {
		return (value(UNITS::kg) > mass.value(UNITS::kg));
	}
	bool operator>= (Mass mass) {
		return (value(UNITS::kg) >= mass.value(UNITS::kg));
	}
	bool operator< (Mass mass) {
		return (value(UNITS::kg) < mass.value(UNITS::kg));
	}
	bool operator<= (Mass mass) {
		return (value(UNITS::kg) <= mass.value(UNITS::kg));
	}
	bool operator== (Mass mass) {
		return (value(UNITS::kg) == mass.value(UNITS::kg));
	}
	bool operator!= (Mass mass) {
		return (value(UNITS::kg) != mass.value(UNITS::kg));
	}
protected:
	double mass_in_kg;
};

class Force {
	//N, lbf
public:
	Force() {
		force_in_N = 0;
	}
	//N, lbf
	Force(double value, UNITS::ForceUnits units) {
		set(value, units);
	}
	//N, lbf
	void set(double value, UNITS::ForceUnits units) {
		switch (units) {
		case UNITS::N:
			force_in_N = value;
			break;
		case UNITS::lbf:
			force_in_N = value / .2248089431;
			break;
		}
	}
	//N, lbf
	double value(UNITS::ForceUnits units) {
		switch (units) {
		case UNITS::N:
			return force_in_N;
			break;
		case UNITS::lbf:
			return force_in_N * .2248089431;
			break;
		}
	}
	Force operator+ (Force force) {
		return Force(value(UNITS::N) + force.value(UNITS::N), UNITS::N);
	}
	Force operator- (Force force) {
		return Force(value(UNITS::N) - force.value(UNITS::N), UNITS::N);
	}
	Force operator* (double val) {
		return Force(value(UNITS::N) * val, UNITS::N);
	}
	Force operator/ (double val) {
		return Force(value(UNITS::N) / val, UNITS::N);
	}
	Energy operator* (Length distance) {
		return Energy(value(UNITS::N) + distance.value(UNITS::m), UNITS::J);
	}
	Acceleration operator/ (Mass mass) {
		return Acceleration(value(UNITS::N) / mass.value(UNITS::kg), UNITS::m_s2);
	}
	Mass operator/ (Acceleration accel) {
		return Mass(value(UNITS::N) / accel.value(UNITS::m_s2), UNITS::kg);
	}
	Pressure operator/ (Area area) {
		return Pressure(value(UNITS::N) / area.value(UNITS::m2), UNITS::Pa);
	}
	bool operator> (Force force) {
		return (value(UNITS::N) > force.value(UNITS::N));
	}
	bool operator>= (Force force) {
		return (value(UNITS::N) >= force.value(UNITS::N));
	}
	bool operator< (Force force) {
		return (value(UNITS::N) < force.value(UNITS::N));
	}
	bool operator<= (Force force) {
		return (value(UNITS::N) <= force.value(UNITS::N));
	}
	bool operator== (Force force) {
		return (value(UNITS::N) == force.value(UNITS::N));
	}
	bool operator!= (Force force) {
		return (value(UNITS::N) != force.value(UNITS::N));
	}
	bool operator++() {
		return (value(UNITS::N) > 0);
	}
	bool operator--() {
		return (value(UNITS::N) < 0);
	}
protected:
	double force_in_N;
};

class Pressure {
	//Pa, kPa, MPa, psi, mmHg, inH2O, bar, atm
public:
	Pressure() {
		pressure_in_Pa = 0;
	}
	//Pa, kPa, MPa, psi, mmHg, inH2O, bar, atm
	Pressure(double value, UNITS::PressureUnits units) {
		set(value, units);
	}
	//Pa, kPa, MPa, psi, mmHg, inH2O, bar, atm
	void set(double value, UNITS::PressureUnits units) {
		switch (units) {
		case UNITS::Pa:
			pressure_in_Pa = value;
			break;
		case UNITS::kPa:
			pressure_in_Pa = value * 1000;
			break;
		case UNITS::MPa:
			pressure_in_Pa = value * 1000000;
			break;
		case UNITS::psi:
			pressure_in_Pa = value * 6894.75729317;
			break;
		case UNITS::mmHg:
			pressure_in_Pa = value * 133.322387415;
			break;
		case UNITS::inH2O:
			pressure_in_Pa = value * 249.08891;
			break;
		case UNITS::bar:
			pressure_in_Pa = value * 100000;
			break;
		case UNITS::atm:
			pressure_in_Pa = value * 101325;
			break;
		}
	}
	//Pa, kPa, MPa, psi, mmHg, inH2O, bar, atm
	double value(UNITS::PressureUnits units) {
		switch (units) {
		case UNITS::Pa:
			return pressure_in_Pa;
			break;
		case UNITS::kPa:
			return pressure_in_Pa / 1000;
			break;
		case UNITS::MPa:
			return pressure_in_Pa / 1000000;
			break;
		case UNITS::psi:
			return pressure_in_Pa / 6894.75729317;
			break;
		case UNITS::mmHg:
			return pressure_in_Pa / 133.322387415;
			break;
		case UNITS::inH2O:
			return pressure_in_Pa / 249.08891;
			break;
		case UNITS::bar:
			return pressure_in_Pa / 100000;
			break;
		case UNITS::atm:
			return pressure_in_Pa / 101325;
			break;
		}
	}
	Pressure operator+ (Pressure pressure) {
		return Pressure(value(UNITS::Pa) + pressure.value(UNITS::Pa), UNITS::Pa);
	}
	Pressure operator- (Pressure pressure) {
		return Pressure(value(UNITS::Pa) - pressure.value(UNITS::Pa), UNITS::Pa);
	}
	Pressure operator* (double val) {
		return Pressure(value(UNITS::Pa) * val, UNITS::Pa);
	}
	Pressure operator/ (double val) {
		return Pressure(value(UNITS::Pa) / val, UNITS::Pa);
	}
	Force operator* (Area area) {
		return Force(area.value(UNITS::m2) * value(UNITS::Pa), UNITS::N);
	}
	bool operator> (Pressure press) {
		return (value(UNITS::Pa) > press.value(UNITS::Pa));
	}
	bool operator>= (Pressure press) {
		return (value(UNITS::Pa) >= press.value(UNITS::Pa));
	}
	bool operator< (Pressure press) {
		return (value(UNITS::Pa) < press.value(UNITS::Pa));
	}
	bool operator<= (Pressure press) {
		return (value(UNITS::Pa) <= press.value(UNITS::Pa));
	}
	bool operator== (Pressure press) {
		return (value(UNITS::Pa) == press.value(UNITS::Pa));
	}
	bool operator!= (Pressure press) {
		return (value(UNITS::Pa) != press.value(UNITS::Pa));
	}
	bool operator++() {
		return (value(UNITS::Pa) > 0);
	}
	bool operator--() {
		return (value(UNITS::Pa) < 0);
	}
protected:
	double pressure_in_Pa;
};

class Energy {
	//J, kJ, mJ, kWh, hph, BTU, cal, kCal
public:
	Energy() {
		energy_in_J = 0;
	}
	//J, kJ, mJ, kWh, hph, BTU, cal, kCal
	Energy(double val, UNITS::EnergyUnits units) {
		set(val, units);
	}
	//J, kJ, mJ, kWh, hph, BTU, cal, kCal
	void set(double val, UNITS::EnergyUnits units) {
		switch (units) {
		case UNITS::J:
			energy_in_J = val;
			break;
		case UNITS::kJ:
			energy_in_J = val * 1000;
			break;
		case UNITS::MJ:
			energy_in_J = val * 1000000;
			break;
		case UNITS::kWh:
			energy_in_J = val * 3600000;
			break;
		case UNITS::hph:
			energy_in_J = val * 2684519.5368856;
			break;
		case UNITS::BTU:
			energy_in_J = val * 1055.05585262;
			break;
		case UNITS::cal:
			energy_in_J = val * 4.184;
			break;
		case UNITS::kCal:
			energy_in_J = val * 4184;
			break;
		}
	}
	double value(UNITS::EnergyUnits units) {
		switch (units) {
		case UNITS::J:
			return energy_in_J;
			break;
		case UNITS::kJ:
			return energy_in_J / 1000;
			break;
		case UNITS::MJ:
			return energy_in_J / 1000000;
			break;
		case UNITS::kWh:
			return energy_in_J / 3600000;
			break;
		case UNITS::hph:
			return energy_in_J / 2684519.5368856;
			break;
		case UNITS::BTU:
			return energy_in_J / 1055.05585262;
			break;
		case UNITS::cal:
			return energy_in_J / 4.184;
			break;
		case UNITS::kCal:
			return energy_in_J / 4184;
			break;
		}
	}
	Energy operator+ (Energy energy) {
		return Energy(value(UNITS::J) + energy.value(UNITS::J), UNITS::J);
	}
	Energy operator- (Energy energy) {
		return Energy(value(UNITS::J) - energy.value(UNITS::J), UNITS::J);
	}
	Energy operator* (double val) {
		return Energy(value(UNITS::J) * val, UNITS::J);
	}
	Energy operator/ (double val) {
		return Energy(value(UNITS::J) / val, UNITS::J);
	}
	Power operator/ (Duration time) {
		return Power(value(UNITS::J) / time.value(UNITS::s), UNITS::W);
	}
	Force operator/ (Length distance) {
		return Force(value(UNITS::J) / distance.value(UNITS::m), UNITS::N);
	}
	Length operator/ (Force force) {
		return Length(value(UNITS::J) / force.value(UNITS::N), UNITS::m);
	}
	Pressure operator/ (Volume vol) {
		return Pressure(value(UNITS::J) / vol.value(UNITS::m3), UNITS::Pa);
	}
	Volume operator/ (Pressure p) {
		return Volume(value(UNITS::J) / p.value(UNITS::Pa), UNITS::m3);
	}
	void operator= (Torque torque) {
		set(torque.value(UNITS::Nm), UNITS::J);
	}
	bool operator> (Energy energy) {
		return (value(UNITS::J) > energy.value(UNITS::J));
	}
	bool operator>= (Energy energy) {
		return (value(UNITS::J) > energy.value(UNITS::J));
	}
	bool operator< (Energy energy) {
		return (value(UNITS::J) < energy.value(UNITS::J));
	}
	bool operator<= (Energy energy) {
		return (value(UNITS::J) <= energy.value(UNITS::J));
	}
	bool operator== (Energy energy) {
		return (value(UNITS::J) == energy.value(UNITS::J));
	}
	bool operator!= (Energy energy) {
		return (value(UNITS::J) != energy.value(UNITS::J));
	}
	operator Torque() {
		return Torque(value(UNITS::J), UNITS::Nm);
	}
protected:
	double energy_in_J;
};

class Power {
	//W, kW, MW, mW, hp, BTU_h
public:
	Power() {
		power_in_W = 0;
	}
	//W, kW, MW, mW, hp, BTU_h
	Power(double val, UNITS::PowerUnits units) {
		set(val, units);
	}
	//W, kW, MW, mW, hp, BTU_h
	void set(double val, UNITS::PowerUnits units) {
		switch (units) {
		case UNITS::W:
			power_in_W = val;
			break;
		case UNITS::kW:
			power_in_W = val * 1000;
			break;
		case UNITS::MW:
			power_in_W = val * 1000000;
			break;
		case UNITS::mW:
			power_in_W = val / 1000;
			break;
		case UNITS::hp:
			power_in_W = val * 745.699872;
			break;
		case UNITS::BTU_h:
			power_in_W = val / 3.41;
			break;
		}
	}
	//W, kW, MW, mW, cal, kCal, hp, BTU_h
	double value(UNITS::PowerUnits units) {
		switch (units) {
		case UNITS::W:
			return power_in_W;
			break;
		case UNITS::kW:
			return power_in_W / 1000;
			break;
		case UNITS::MW:
			return power_in_W / 1000000;
			break;
		case UNITS::mW:
			return power_in_W * 1000;
			break;
		case UNITS::hp:
			return power_in_W / 745.699872;
			break;
		case UNITS::BTU_h:
			return power_in_W * 3.41;
			break;
		}

	}
	Power operator+ (Power energy) {
		return Power(value(UNITS::W) + energy.value(UNITS::W), UNITS::W);
	}
	Power operator- (Power energy) {
		return Power(value(UNITS::W) - energy.value(UNITS::W), UNITS::W);
	}
	Power operator* (double val) {
		return Power(value(UNITS::W) * val, UNITS::W);
	}
	Power operator/ (double val) {
		return Power(value(UNITS::W) / val, UNITS::W);
	}
	Energy operator* (Duration time) {
		return Energy(value(UNITS::W) * time.value(UNITS::s), UNITS::J);
	}
	Voltage operator/ (Current current) {
		return Voltage(value(UNITS::W) / current.value(UNITS::A), UNITS::V);
	}
	Current operator/ (Voltage volts) {
		return Current(value(UNITS::W) / volts.value(UNITS::V), UNITS::A);
	}
	Speed operator/ (Force force) {
		return Speed(value(UNITS::W) / force.value(UNITS::N), UNITS::m_s);
	}
	Force operator/ (Speed velocity) {
		return Force(value(UNITS::W) / velocity.value(UNITS::m_s), UNITS::N);
	}
	bool operator> (Power energy) {
		return (value(UNITS::W) > energy.value(UNITS::W));
	}
	bool operator>= (Power energy) {
		return (value(UNITS::W) > energy.value(UNITS::W));
	}
	bool operator< (Power energy) {
		return (value(UNITS::W) < energy.value(UNITS::W));
	}
	bool operator<= (Power energy) {
		return (value(UNITS::W) <= energy.value(UNITS::W));
	}
	bool operator== (Power energy) {
		return (value(UNITS::W) == energy.value(UNITS::W));
	}
	bool operator!= (Power energy) {
		return (value(UNITS::W) != energy.value(UNITS::W));
	}
protected:
	double power_in_W;
};

class Density {
	//kg_m3, g_cm3, lb_gal
public:
	Density() {
		density_relative_to_water = 0;
	}
	//kg_m3, g_cm3, lb_gal
	Density(double val, UNITS::DensityUnits units) {
		set(val, units);
	}
	//kg_m3, g_cm3, lb_gal
	void set(double val, UNITS::DensityUnits units) {
		switch (units) {
		case UNITS::kg_m3:
			density_relative_to_water = val / 1000;
			break;
		case UNITS::g_cm3:
			density_relative_to_water = val;
			break;
		case UNITS::lb_gal:
			density_relative_to_water = val * 8.34540445;
			break;
		}
	}
	//kg_m3, g_cm3, lb_gal
	double value(UNITS::DensityUnits units) {
		switch (units) {
		case UNITS::kg_m3:
			return density_relative_to_water * 1000;
			break;
		case UNITS::g_cm3:
			return density_relative_to_water;
			break;
		case UNITS::lb_gal:
			return density_relative_to_water / 8.34540445;
			break;
		}

	}
	Density operator+ (Density energy) {
		return Density(value(UNITS::kg_m3) + energy.value(UNITS::kg_m3), UNITS::kg_m3);
	}
	Density operator- (Density energy) {
		return Density(value(UNITS::kg_m3) - energy.value(UNITS::kg_m3), UNITS::kg_m3);
	}
	Density operator* (double val) {
		return Density(value(UNITS::kg_m3) * val, UNITS::kg_m3);
	}
	Density operator/ (double val) {
		return Density(value(UNITS::kg_m3) / val, UNITS::kg_m3);
	}
	Mass operator* (Volume vol) {
		return Mass(value(UNITS::g_cm3) * vol.value(UNITS::cm3), UNITS::gram);
	}
	bool operator> (Density energy) {
		return (value(UNITS::kg_m3) > energy.value(UNITS::kg_m3));
	}
	bool operator>= (Density energy) {
		return (value(UNITS::kg_m3) > energy.value(UNITS::kg_m3));
	}
	bool operator< (Density energy) {
		return (value(UNITS::kg_m3) < energy.value(UNITS::kg_m3));
	}
	bool operator<= (Density energy) {
		return (value(UNITS::kg_m3) <= energy.value(UNITS::kg_m3));
	}
	bool operator== (Density energy) {
		return (value(UNITS::kg_m3) == energy.value(UNITS::kg_m3));
	}
	bool operator!= (Density energy) {
		return (value(UNITS::kg_m3) != energy.value(UNITS::kg_m3));
	}
protected:
	double density_relative_to_water;
};

class Temperature {
	//C, K, F, R
public:
	//defaults to 0C
	Temperature() {
		set(0, UNITS::C);
	}
	//C, K, F, R
	Temperature(double value, UNITS::TemperatureUnits units) {
		set(value, units);
	}
	//C, K, F, R
	void set(double value, UNITS::TemperatureUnits units) {
		switch (units) {
		case UNITS::C:
			temperature_in_K = value + 273.15;
			break;
		case UNITS::K:
			temperature_in_K = value;
			break;
		case UNITS::F:
			temperature_in_K = (value + 459.67) / 1.8;
			break;
		case UNITS::R:
			temperature_in_K = value / 1.8;
			break;
		}
	}
	//C, K, F, R
	double value(UNITS::TemperatureUnits units) {
		switch (units) {
		case UNITS::C:
			return temperature_in_K - 273.15;
			break;
		case UNITS::K:
			return temperature_in_K;
			break;
		case UNITS::F:
			return temperature_in_K * 1.8 - 459.67;
			break;
		case UNITS::R:
			return temperature_in_K * 1.8;
			break;
		}
	}
	Temperature operator+ (Temperature temp) {
		return Temperature(value(UNITS::K) + temp.value(UNITS::K), UNITS::K);
	}
	Temperature operator- (Temperature temp) {
		return Temperature(value(UNITS::K) - temp.value(UNITS::K), UNITS::K);
	}
	bool operator> (Temperature temp) {
		return (value(UNITS::K) > temp.value(UNITS::K));
	}
	bool operator>= (Temperature temp) {
		return (value(UNITS::K) >= temp.value(UNITS::K));
	}
	bool operator< (Temperature temp) {
		return (value(UNITS::K) < temp.value(UNITS::K));
	}
	bool operator<= (Temperature temp) {
		return (value(UNITS::K) <= temp.value(UNITS::K));
	}
	bool operator== (Temperature temp) {
		return (value(UNITS::K) == temp.value(UNITS::K));
	}
	bool operator!= (Temperature temp) {
		return (value(UNITS::K) != temp.value(UNITS::K));
	}
protected:
	double temperature_in_K;
};

class Voltage {
public:
	Voltage() {
		voltage_in_V = 0;
	}
	//value in Volts
	Voltage(double val) {
		set(val, UNITS::V);
	}
	//V, mV, kV, MV		
	Voltage(double val, UNITS::VoltageUnits units) {
		set(val, units);
	}
	//V, mV, kV, MV
	void set(double val, UNITS::VoltageUnits units) {
		switch (units) {
		case UNITS::V:
			voltage_in_V = val;
			break;
		case UNITS::mV:
			voltage_in_V = val / 1000;
			break;
		case UNITS::kV:
			voltage_in_V = val * 1000;
			break;
		case UNITS::MV:
			voltage_in_V = val * 1000000;
			break;
		}
	}
	//V, mV, kV, MV
	double value(UNITS::VoltageUnits units) {
		switch (units) {
		case UNITS::V:
			return voltage_in_V;
			break;
		case UNITS::mV:
			return voltage_in_V * 1000;
			break;
		case UNITS::kV:
			return voltage_in_V / 1000;
			break;
		case UNITS::MV:
			return voltage_in_V / 1000000;
			break;
		}
	}
	//value in Volts
	double value() {
		return value(UNITS::V);
	}
	Voltage operator+(Voltage v) {
		return Voltage(value(UNITS::V) + v.value(UNITS::V), UNITS::V);
	}
	Voltage operator-(Voltage v) {
		return Voltage(value(UNITS::V) - v.value(UNITS::V), UNITS::V);
	}
	Voltage operator* (double val) {
		return Voltage(value(UNITS::V) * val, UNITS::V);
	}
	Voltage operator/ (double val) {
		return Voltage(value(UNITS::V) / val, UNITS::V);
	}
	Power operator* (Current c) {
		return Power(value(UNITS::V) * c.value(UNITS::A), UNITS::W);
	}
	Resistance operator/ (Current c) {
		return Resistance(value(UNITS::V) / c.value(UNITS::A), UNITS::Ohm);
	}
	bool operator> (Voltage v) {
		return (value(UNITS::V) > v.value(UNITS::V));
	}
	bool operator>= (Voltage v) {
		return (value(UNITS::V) >= v.value(UNITS::V));
	}
	bool operator< (Voltage v) {
		return (value(UNITS::V) < v.value(UNITS::V));
	}
	bool operator<= (Voltage v) {
		return (value(UNITS::V) <= v.value(UNITS::V));
	}
	bool operator== (Voltage v) {
		return (value(UNITS::V) == v.value(UNITS::V));
	}
	bool operator!= (Voltage v) {
		return (value(UNITS::V) != v.value(UNITS::V));
	}
	bool operator++() {
		return (value(UNITS::V) > 0);
	}
	bool operator--() {
		return (value(UNITS::V) < 0);
	}
protected:
	double voltage_in_V;
};

class Current {
public:
	Current() {
		current_in_A = 0;
	}
	//current in Amps
	Current(double val) {
		set(val, UNITS::A);
	}
	//A, mA, kA, MA
	Current(double val, UNITS::CurrentUnits units) {
		set(val, units);
	}
	//A, mA, kA, MA
	void set(double val, UNITS::CurrentUnits units) {
		switch (units) {
		case UNITS::A:
			current_in_A = val;
			break;
		case UNITS::kA:
			current_in_A = val * 1000;
			break;
		case UNITS::mA:
			current_in_A = val / 1000;
			break;
		case UNITS::MA:
			current_in_A = val * 1000000;
			break;
		}
	}
	//current in Amps
	void set(double val) {
		set(val, UNITS::A);
	}
	//A, mA, kA, MA
	double value(UNITS::CurrentUnits units) {
		switch (units) {
		case UNITS::A:
			return current_in_A;
			break;
		case UNITS::kA:
			return current_in_A / 1000;
			break;
		case UNITS::mA:
			return current_in_A * 1000;
			break;
		case UNITS::MA:
			return current_in_A / 1000000;
			break;
		}
	}
	//current in Amps
	double value() {
		return current_in_A;
	}
	Current operator+(Current c) {
		return Current(value(UNITS::A) + c.value(UNITS::A), UNITS::A);
	}
	Current operator-(Current c) {
		return Current(value(UNITS::A) - c.value(UNITS::A), UNITS::A);
	}
	Current operator*(double val) {
		return Current(value(UNITS::A) * val, UNITS::A);
	}
	Current operator/(double val) {
		return Current(value(UNITS::A) / val, UNITS::A);
	}
	Power operator* (Voltage v) {
		return Power(value(UNITS::A) * v.value(UNITS::V), UNITS::W);
	}
	bool operator> (Current c) {
		return (value(UNITS::A) > c.value(UNITS::A));
	}
	bool operator>= (Current c) {
		return (value(UNITS::A) >= c.value(UNITS::A));
	}
	bool operator< (Current c) {
		return (value(UNITS::A) < c.value(UNITS::A));
	}
	bool operator<= (Current c) {
		return (value(UNITS::A) <= c.value(UNITS::A));
	}
	bool operator== (Current c) {
		return (value(UNITS::A) == c.value(UNITS::A));
	}
	bool operator!= (Current c) {
		return (value(UNITS::A) != c.value(UNITS::A));
	}
	bool operator++() {
		return (value(UNITS::A) > 0);
	}
	bool operator--() {
		return (value(UNITS::A) < 0);
	}
protected:
	double current_in_A;
};

class Torque {
public:
	Torque() {
		torque_in_Nm = 0;
	}
	//Nm, inlb, ftlb
	Torque(double val, UNITS::TorqueUnits units) {
		set(val, units);
	}
	//Nm, inlb, ftlb
	//Nm, inlb, ftlb
	void set(double val, UNITS::TorqueUnits units) {
		switch (units) {
		case UNITS::Nm:
			torque_in_Nm = val;
			break;
		case UNITS::inlb:
			torque_in_Nm = val / 8.85074576737892;
			break;
		case UNITS::ftlb:
			torque_in_Nm = val / (12 * 8.85074576737892);
			break;
		}
	}
	//Nm, inlb, ftlb
	//Nm, inlb, ftlb
	double value(UNITS::TorqueUnits units) {
		switch (units) {
		case UNITS::Nm:
			return torque_in_Nm;
			break;
		case UNITS::inlb:
			return torque_in_Nm * 8.85074576737892;
			break;
		case UNITS::ftlb:
			return torque_in_Nm * (12 * 8.85074576737892);
			break;
		}
	}
	Torque operator+ (Torque t) {
		return Torque(value(UNITS::Nm) + t.value(UNITS::Nm), UNITS::Nm);
	}
	Torque operator- (Torque t) {
		return Torque(value(UNITS::Nm) - t.value(UNITS::Nm), UNITS::Nm);
	}
	Torque operator* (double val) {
		return Torque(value(UNITS::Nm) * val, UNITS::Nm);
	}
	Torque operator/ (double val) {
		return Torque(value(UNITS::Nm) / val, UNITS::Nm);
	}
	Length operator/ (Force f) {
		return Length(value(UNITS::Nm) / f.value(UNITS::N), UNITS::m);
	}
	Force operator/ (Length l) {
		return Force(value(UNITS::Nm) / l.value(UNITS::m), UNITS::N);
	}
	/*Power operator* (RotationSpeed speed) {
		Power myPower = Power(value(UNITS::Nm) * speed.value(UNITS::rev_s) * 6.28318530718, UNITS::W);
		return myPower;
			//Power(value(UNITS::Nm) * speed.value(UNITS::rev_s) * 6.28318530718, UNITS::W);
	}*/
	bool operator> (Torque t) {
		return (value(UNITS::Nm) > t.value(UNITS::Nm));
	}
	bool operator>= (Torque t) {
		return (value(UNITS::Nm) > t.value(UNITS::Nm));
	}
	bool operator< (Torque t) {
		return (value(UNITS::Nm) > t.value(UNITS::Nm));
	}
	bool operator<= (Torque t) {
		return (value(UNITS::Nm) <= t.value(UNITS::Nm));
	}
	bool operator== (Torque t) {
		return (value(UNITS::Nm) == t.value(UNITS::Nm));
	}
	bool operator!= (Torque t) {
		return (value(UNITS::Nm) != t.value(UNITS::Nm));
	}
	bool operator++() {
		return (value(UNITS::Nm) > 0);
	}
	bool operator--() {
		return (value(UNITS::Nm) < 0);
	}
	operator Energy() {
		return Energy(value(UNITS::Nm), UNITS::J);
	}
protected:
	double torque_in_Nm;
};

class RotationSpeed {
public:
	RotationSpeed() {
		rotationSpeed_in_rpm = 0;
	}
	//rpm, rev_s, rad_s
	RotationSpeed(double val, UNITS::RotationSpeedUnits units) {
		set(val, units);
	}
	//rpm, rev_s, rad_s
	//rpm, rev_s, rad_s
	void set(double val, UNITS::RotationSpeedUnits units) {
		switch (units) {
		case (UNITS::rpm):
			rotationSpeed_in_rpm = val;
			break;
		case(UNITS::rev_s):
			rotationSpeed_in_rpm = val / 60;
			break;
		case(UNITS::rad_s):
			rotationSpeed_in_rpm = val / (6.28 * 60);
			break;
		case(UNITS::deg_s):
			rotationSpeed_in_rpm = val / (360 * 60);
			break;
		}
	}
	//rpm, rev_s, rad_s
	//rpm, rev_s, rad_s
	double value(UNITS::RotationSpeedUnits units) {
		switch (units) {
		case (UNITS::rpm):
			return rotationSpeed_in_rpm;
			break;
		case(UNITS::rev_s):
			return rotationSpeed_in_rpm * 60;
			break;
		case(UNITS::rad_s):
			return rotationSpeed_in_rpm * (6.28 * 60);
			break;
		case(UNITS::deg_s):
			return rotationSpeed_in_rpm * (360 * 60);
			break;
		}
	}
	RotationSpeed operator+(RotationSpeed spd) {
		return RotationSpeed(value(UNITS::rpm) + spd.value(UNITS::rpm), UNITS::rpm);
	}
	RotationSpeed operator-(RotationSpeed spd) {
		return RotationSpeed(value(UNITS::rpm) - spd.value(UNITS::rpm), UNITS::rpm);
	}
	RotationSpeed operator*(double val) {
		return RotationSpeed(value(UNITS::rpm) * val, UNITS::rpm);
	}
	RotationSpeed operator/(double val) {
		return RotationSpeed(value(UNITS::rpm) / val, UNITS::rpm);
	}
	Power operator*(Torque torque) {
		double RPM = value(UNITS::rpm);
		if (RPM < 0) {
			RPM = -RPM;;
		}
		double t = torque.value(UNITS::Nm);
		if (torque--) {
			t = -t;
		}
		return Power(RPM * t, UNITS::W);
	}
	Angle operator*(Duration time) {
		return Angle(value(UNITS::rpm) * time.value(UNITS::min), REVOLUTIONS);
	}
	bool operator> (RotationSpeed speed) {
		return (value(UNITS::rpm) > speed.value(UNITS::rpm));
	}
	bool operator>= (RotationSpeed speed) {
		return (value(UNITS::rpm) >= speed.value(UNITS::rpm));
	}
	bool operator< (RotationSpeed speed) {
		return (value(UNITS::rpm) < speed.value(UNITS::rpm));
	}
	bool operator<= (RotationSpeed speed) {
		return (value(UNITS::rpm) <= speed.value(UNITS::rpm));
	}
	bool operator== (RotationSpeed speed) {
		return (value(UNITS::rpm) == speed.value(UNITS::rpm));
	}
	bool operator!= (RotationSpeed speed) {
		return (value(UNITS::rpm) != speed.value(UNITS::rpm));
	}
	bool operator++() {
		return (value(UNITS::rpm) > 0);
	}
	bool operator--() {
		return (value(UNITS::rpm) < 0);
	}

protected:
	double rotationSpeed_in_rpm;
};

class Resistance {
public:
	Resistance() {
		resistance_in_Ohm = 0;
	}
	//Ohm, mOhm, kOhm, MOhm
	Resistance(double val, UNITS::ResistanceUnits units) {
		set(val, units);
	}
	Resistance(double val) {
		set(val, UNITS::Ohm);
	}
	//Ohm, mOhm, kOhm, MOhm
	// Ohm, mOhm, kOhm, MOhm
	void set(double val, UNITS::ResistanceUnits units) {
		switch (units) {
		case(UNITS::Ohm):
			resistance_in_Ohm = val;
			break;
		case(UNITS::mOhm):
			resistance_in_Ohm = val * .001;
			break;
		case(UNITS::kOhm):
			resistance_in_Ohm = val * 1000;
			break;
		case(UNITS::MOhm):
			resistance_in_Ohm = val * 1000000;
			break;
		}
	}
	//Ohm, mOhm, kOhm, MOhm
	//Ohm, mOhm, kOhm, MOhm
	double value(UNITS::ResistanceUnits units) {
		switch (units) {
		case(UNITS::Ohm):
			return resistance_in_Ohm;
			break;
		case(UNITS::mOhm):
			return resistance_in_Ohm * 1000;
			break;
		case(UNITS::kOhm):
			return resistance_in_Ohm * .001;
			break;
		case(UNITS::MOhm):
			return resistance_in_Ohm * .000001;
			break;
		}

	}
	Resistance operator+(Resistance R) {
		return Resistance(value(UNITS::Ohm) + R.value(UNITS::Ohm), UNITS::Ohm);
	}
	Resistance operator-(Resistance R) {
		return Resistance(value(UNITS::Ohm) - R.value(UNITS::Ohm), UNITS::Ohm);
	}
	Resistance operator*(double val) {
		return Resistance(value(UNITS::Ohm) * val, UNITS::Ohm);
	}
	Resistance operator/(double val) {
		return Resistance(value(UNITS::Ohm) / val, UNITS::Ohm);
	}
	Voltage operator*(Current c) {
		return Voltage(value(UNITS::Ohm) * c.value(UNITS::A), UNITS::V);
	}
	bool operator>(Resistance R) {
		return (value(UNITS::Ohm) > R.value(UNITS::Ohm));
	}
	bool operator>=(Resistance R) {
		return (value(UNITS::Ohm) >= R.value(UNITS::Ohm));
	}
	bool operator<(Resistance R) {
		return (value(UNITS::Ohm) < R.value(UNITS::Ohm));
	}
	bool operator<=(Resistance R) {
		return (value(UNITS::Ohm) <= R.value(UNITS::Ohm));
	}
	bool operator==(Resistance R) {
		return (value(UNITS::Ohm) == R.value(UNITS::Ohm));
	}
	bool operator!=(Resistance R) {
		return (value(UNITS::Ohm) != R.value(UNITS::Ohm));
	}
protected:
	double resistance_in_Ohm;
};

class Capacitance {
public:
	Capacitance() {
		capacitance_in_Farad = 0;
	}
	//Farad, uF, mF, nF, pF
	Capacitance(double val, UNITS::CapacitanceUnits units) {
		set(val, units);
	}
	Capacitance(double val) {
		set(val, UNITS::Farad);
	}
	//Farad, uF, mF, nF, pF
	void set(double val, UNITS::CapacitanceUnits units) {
		switch (units) {
		case(UNITS::Farad):
			capacitance_in_Farad = val;
			break;
		case(UNITS::mF):
			capacitance_in_Farad = val * 0.001;
			break;
		case(UNITS::uF):
			capacitance_in_Farad = val * 0.000001;
			break;
		case(UNITS::nF):
			capacitance_in_Farad = val * 0.000000001;
			break;
		case(UNITS::pF):
			capacitance_in_Farad = val * 0.000000000001;
			break;
		}
	}
	//Farad, uF, mF, nF, pF
	double value(UNITS::CapacitanceUnits units) {
		switch (units) {
		case(UNITS::Farad):
			return capacitance_in_Farad;
			break;
		case(UNITS::mF):
			return capacitance_in_Farad * 1000;
			break;
		case(UNITS::uF):
			return capacitance_in_Farad * 1000000;
			break;
		case(UNITS::nF):
			return capacitance_in_Farad * 1000000000;
			break;
		case(UNITS::pF):
			return capacitance_in_Farad * 1000000000000;
			break;
		}
	}
	Capacitance operator+(Capacitance cap) {
		return Capacitance(value(UNITS::Farad) + cap.value(UNITS::Farad), UNITS::Farad);
	}
	Capacitance operator-(Capacitance cap) {
		return Capacitance(value(UNITS::Farad) - cap.value(UNITS::Farad), UNITS::Farad);
	}
	Capacitance operator*(double val) {
		return Capacitance(value(UNITS::Farad) * val, UNITS::Farad);
	}
	Capacitance operator/(double val) {
		return Capacitance(value(UNITS::Farad) / val, UNITS::Farad);
	}
	bool operator>(Capacitance cap) {
		return (value(UNITS::Farad) > cap.value(UNITS::Farad));
	}
	bool operator>=(Capacitance cap) {
		return (value(UNITS::Farad) >= cap.value(UNITS::Farad));
	}
	bool operator< (Capacitance cap) {
		return (value(UNITS::Farad) < cap.value(UNITS::Farad));
	}
	bool operator<=(Capacitance cap) {
		return (value(UNITS::Farad) <= cap.value(UNITS::Farad));
	}
	bool operator==(Capacitance cap) {
		return (value(UNITS::Farad) == cap.value(UNITS::Farad));
	}
	bool operator!=(Capacitance cap) {
		return (value(UNITS::Farad) != cap.value(UNITS::Farad));
	}
protected:
	double capacitance_in_Farad;
};
