#include "uds_parameters.h"

/* The extended LARGE DISPLAY PARAMETERS' names*/

/*
************************************************************************************
| Warning:	The float variables x/y used in this file are only compatible with    	|
|			the new Printf function introduced on 20/02/2026 (by @netzmark)			|
| This file will show incorrect values ​​when used with an older version of Printf.	|
************************************************************************************
*/

#if defined(LARGE_DISPLAY)					//by @netzmark

	float dashboardParamCouple[2];
	float dashboardParamMaxHold[2]; // stores max value for each displayed param (used by Max Hold feature)

	uint8_t shownParamsArray[240];
	uint8_t params_setup_dashboardPageIndex=0;
	uint8_t total_pages_in_params_setup_dashboard_menu=0;

	uint8_t total_pages_in_dashboard_menu_gasoline=33;
	uint8_t total_pages_in_dashboard_menu_diesel=59;
	uint8_t currentParamElementSelection=0;


	    // Costruzione della stringa
	    //buildLineWithFormat(template, power, torque, result);


	/*
	 * fx.y Fixed-Width Formatting Specification
	 *
	 * This formatter implements a deterministic, fixed-width numeric format
	 * intended for embedded UI/dashboard rendering. The behavior differs
	 * intentionally from standard printf in order to guarantee stable layout.
	 *
	 * Integer part (x):
	 * - Defines the maximum number of digits allowed for the integer part.
	 * - Left-padding with spaces is applied if the integer digit count < x.
	 * - If the integer digit count exceeds x, the entire numeric field
	 *   is replaced with an overflow pattern ("###").
	 * - The integer width is strictly fixed and does not expand dynamically
	 *   (unlike printf, where width is a minimum field size).
	 *
	 * Fractional part (y):
	 * - Defines the exact number of digits displayed after the decimal point.
	 * - The value is rounded to y fractional digits.
	 * - Trailing zeros are appended if necessary to ensure exactly y digits.
	 *
	 * Field properties:
	 * - Total field width = x + (y > 0 ? 1 : 0) + y.
	 * - The decimal separator position is constant.
	 * - Units (e.g., V, %, etc.) remain visually aligned across updates.
	 *
	 * Design rationale:
	 * - Ensures deterministic rendering behavior.
	 * - Prevents layout shifting.
	 * - Provides explicit overflow signaling.
	 * - Optimized for resource-constrained embedded systems.
	 * - Buffer legth protected
	 */


	//format string $x.yf for float params where y is decimal part and x is integer part
	//format string $enum for enumerator values derived from specific enum arrays

	/* @netzmark: to create multi parameters screens
	 * Now user can use:
	 * 			- single parameter array, sample declaration {20, 20}
	 * 			- dual parameters array, sample declaration {20, 25}
	 * 			- grouped parameters array (3 or 4} using group numbers > 200, sample "normal" declaration i.e. {255, 255}
	 *
	 * Warning: only the numbers 201-255 are alowed as the virtual multi identificators in the uds_params_array
	 * Warning: Left slot rules and illegal combinations are protected in the code:
	 * 						- if {255, 255} is the only "normal" settings form for the virtual groups
	 * 						- if {255, 35} means {255, 255}
	 * 						- if {35, 255} means {35, 35}
	 * 						- if {255, 254} means {255, 255}
	*/

	// Global cache for all UDS parameters (0-99)
	float uds_values_cache[MAX_UDS_PARAMS];

	/* Virtual groups definitions
	 * virtual groups may contain 3 or 4 parameters, for 1 or two parameters use regular single/couple visualization
	 * four sub-adresses must be filled, if only three in use - put the last one as 200 or "UDS_STOP_ID", as shown in the samples below
	*/
	const uds_params_group_element uds_params_groups_array[] = {
	    { 255, {91, 92, 93, 94}},	// Group Misfire C1-C4
	    { 254, {19, 20, 34, 35}},	// Group 41A-byte2, 41A-byte3, SoC-UDS, VBAT-UDS 	(for my IBS debug purposes)
	    { 253, {19, 20, 3, 34}},	// Group 41A-byte2, 41A-byte3, SoC-native,  SoC-UDS (for my IBS debug purposes)
	    { 252, {35, 3, 34, 200}},	// Group VBAT-UDS, SoC-native,  SoC-UDS 			(for my IBS debug purposes)
	    { 251, {35, 3, 34, 200}},	// Group VBAT-UDS, SoC-native,  SoC-UDS 			(for my IBS debug purposes)
	    { 250, {30, 42, 23, 22}},	// Group Temp: oil, water, inlet, outlet
	    { 249, {30, 42, 33, 200}},	// Group Temp: oil, water, gear
	    { 248, {28, 89, 31, 200}},	// Group Temp: oil quantity(L), oil level(mm), oil quality
		{ 247, {35, 34, 96, 200}},	// Group VBAT-UDS, SoC-UDS-BCM, IBS-temperature
//		{ 246, {35, 95, 34, 200}},	// Group VBAT-UDS, SoC-UDS-ECM,  SoC-UDS-BCM
//		{ 245, {35, 3, 21, 200}},	// Group VBAT-UDS, SoC-native-ECM,  SoC-native-BCM
//		{ 244, {35, 95, 34, 200}},	// Group VBAT-UDS, SoC-UDS-ECM,  SoC-UDS-BCM
//		{ 243, {35, 3, 21, 200}},	// Group VBAT-UDS, SoC-native-ECM,  SoC-native-BCM
		{ 242, {1, 2, 25, 200}},	// Group PWR and Torque and Boost pressure
		{ 241, {35, 200, 200, 200}}, // Full charge locked and VBAT-UDS (temporary functionality for temporary switch off)
		{ 240, {45, 46, 47, 48}},	// Group Knock retards
		{ 239, {42, 36, 200, 200}}, // @netzmark: FanBoost1 test: Water temp (42) + A/C pressure (36)
		{ 238, {42, 36, 200, 200}}, // @netzmark: FanBoost2 test: Water temp (42) + A/C pressure (36)
		{ 237, {42, 36, 200, 200}}, // @netzmark: FanBoost OFF test: Water temp (42) + A/C pressure (36)
//	    { 202, {30, 42, 23, 200}}, 			// Sample of three parameters screen declaration, 200 means slot is not used
//	    { 202, {30, 42, 23, UDS_STOP_ID}}, 	// Sample of three parameters screen declaration, UDS_STOP_ID means slot is not used
//	    { 201, {x,  y, v, z}}, 				// Starting address
		{ 200, {200, 200, 200, 200}}											// Guard (STOP) (it's programmable ignored so don't use it but don't change also)
	    //{ UDS_STOP_ID, {UDS_STOP_ID, UDS_STOP_ID, UDS_STOP_ID, UDS_STOP_ID}}	// Guard (STOP) (it's programmable ignored so don't use it but don't change also)
	};
	/* @netzmark: END */

	const	uds_params_couple_element uds_params_array[2][60]={
				{ 	//Gasoline
//					{.name="Power: $3.1fHp, $3.0fNm",					.udsParamId={1,		2		}}, //param couple: PWR and Torque
					{.name="Pwr: $3.1fHp,$3.0fNm,$2.1fbar",				.udsParamId={242,	242		}}, //param couple: PWR and Torque
//					{.name="Oil: $3.0f""\xB0""C, Water: $3.0f""\xB0""C",.udsParamId={5,		42		}}, //param couple: OIL temp. and Water Temp.
					{.name="Oil: $1.2fbar, Temp: $3.0f""\xB0""C",		.udsParamId={0,		5		}}, //param couple: OIL pressure and Oil Temp.d
//					{.name="Oil: $1.2fL, Quality: $3.0f%",				.udsParamId={28,	31		}}, //param couple: OIL quantity(L) and Oil Quality
//					{.name="Oil: $2.0fmm, Quality: $3.0f%",				.udsParamId={89,	31		}}, //param couple: OIL level(mm) and Oil Quality
//					{.name="Oil: $1.2fL, Level: $2.0fmm",				.udsParamId={28,	89		}}, //param couple: OIL quantity(L) and Oil level(mm)
					{.name="Oil: $1.2fL, $2.0fmm, $3.0f%",				.udsParamId={248,	248		}}, // @netzmark virtual group: OIL quantity(L) and Oil level(mm) and Oil Quality
//					{.name="Battery: $3.0f%, $4.1fA",					.udsParamId={34,	4		}}, //param couple: BAT State Of Charge BCM and current
//					{.name="Battery: $2.1fV, $4.1fA",					.udsParamId={35,	4		}}, //param couple: BAT voltage and current
					{.name="Battery: $2.1fV,|SoC: $3.0f%",				.udsParamId={35,	34		}}, // @netzmark: param couple: BAT voltage and State Of Charge BCM
					{.name="Bat: $2.1fV,|$3.0f%, $3.1f""\xB0""C",		.udsParamId={247,   247		}}, // @netzmark: Group VBAT-UDS, SoC-UDS-BCM, IBS-temperature
					{.name="Full Charge OFF:   |$2.1fV",				.udsParamId={241,   241		}}, // @netzmark: Full charge locked and VBAT-UDS
//					{.name="FanBoost OFF:|$3.0f""\xB0""C, $2.2fbar", 	.udsParamId={237, 	237 	}}, // @netzmark: FanBoost test screen
//					{.name="FanBoost1 ON:|$3.0f""\xB0""C, $2.2fbar", 	.udsParamId={239, 	239 	}}, // @netzmark: FanBoost test screen
//					{.name="FanBoost2 ON:|$3.0f""\xB0""C, $2.2fbar", 	.udsParamId={238, 	238 	}}, // @netzmark: FanBoost test screen
//					{.name="+$2.1fV, ECM:$3.0f%, BCM:$3.0f%",			.udsParamId={246,   246		}}, // @netzmark: TO TEST ONLY "VBAT-UDS, SoC-UDS-ECM, SoC-UDS-BCM"
//					{.name="+$2.1fV, 41A:$3.0f%, 424:$3.0f%",			.udsParamId={245,   245		}}, // @netzmark: TO TEST ONLY "Group VBAT-UDS, SoC-native-ECM,  SoC-native-BCM",
//					{.name="_$2.1fV, ECM:$3.0f%, BCM:$3.0f%",			.udsParamId={244,   244		}}, // @netzmark: TO TEST ONLY "VBAT-UDS, SoC-UDS-ECM, SoC-UDS-BCM"
//					{.name="_$2.1fV, 41A:$3.0f%, 424:$3.0f%",			.udsParamId={243,   243		}}, // @netzmark: TO TEST ONLY "Group VBAT-UDS, SoC-native-ECM,  SoC-native-BCM",
//					{.name="IC In/Out: $3.0f/$3.0f""\xB0""C",			.udsParamId={23,	22		}}, // @netzmark: param couple: Intercooler input/output  air temperature
//					{.name="Pressure: $2.1fbar, EGT: $3.0f""\xB0""C",	.udsParamId={24,	40		}}, // @netzmark: Boost Absolute Pressure + Exaust gas temperature
					{.name="EGT/CAT:|$3.0f/$3.0f""\xB0""C",				.udsParamId={40,	41		}}, // @netzmark: param couple: Exhaust/Cat temperature
					{.name="Misfires:$3.0f,   |M/A:$3.0f""\xB0""C",  	.udsParamId={90,	32		}}, // @netzmark: param couple: Total misfire C1-C4 (gasoline) and M/A temp
//					{.name="Misfires total:$3.0f",						.udsParamId={90,	90		}}, // @netzmark virtual group: Total misfire C1-C4 (gasoline)
					{.name="Misfires:|$2.0f; $2.0f; $2.0f; $2.0f;",		.udsParamId={255,   255		}}, // @netzmark: Misfires 1+2+3+4
					{.name="KR: $1.1f""\xB0 ""$1.1f""\xB0|""$1.1f""\xB0 ""$1.1f""\xB0",		.udsParamId={240,   240		}}, // @netzmark: Knock retards 1+2+3+4
//					{.name="$3.0f, $3.0f, $3.0f%, $2.1fV",				.udsParamId={254,   254		}}, // @netzmark: TO TEST ONLY "41A-byte2, 41A-byte3, SoC-UDS, VBAT-UDS"
//					{.name="$3.0f, $3.0f, $3.0f%, $3.0f%",				.udsParamId={253,   253		}}, // @netzmark: TO TEST ONLY "41A-byte2, 41A-byte3, SoC-native, SoC-UDS"
//					{.name="CheatON:  $2.2fV, $2.0f%, $2.0f%",			.udsParamId={252,   252		}}, // @netzmark: TO TEST ONLY "VBAT-UDS, SoC-native, SoC-UDS"
//					{.name="CheatOFF: $2.2fV, $2.0f%, $2.0f%",			.udsParamId={251,   251		}}, // @netzmark: TO TEST ONLY "VBAT-UDS, SoC-native, SoC-UDS"
					{.name="O:$2.0fC W:$2.0fC|In:$2.0fC Out:$2.0fC",	.udsParamId={250,   250		}}, // @netzmark virtual group: "temperatures: oil, water, inlet, outlet"
					{.name="Oil:$3.0fC Water:$3.0fC|AT:$3.0fC",         .udsParamId={249,   249		}}, // @netzmark virtual group: "temperatures: oil, water, A/T gear"
//					{.name="Battery SoC: $3.0f%",						.udsParamId={95,	95		}}, //Battery State Of Charge BCM
//					{.name="Battery current: $4.1fA",					.udsParamId={4,		4		}}, //Battery Current
//					{.name="Battery voltage: $2.1fV",					.udsParamId={35,	35		}}, //Battery Voltage
					{.name="Turbo sensor volt.: $2.2fV",				.udsParamId={26,	26		}}, //Turbo Sensor Voltage
					{.name="Catalyst temperature:|$3.0f""\xB0""C",		.udsParamId={41,	41		}}, //catalytic converter temperature sensor
//					{.name="EGT temperatue: $3.0f""\xB0""C",			.udsParamId={40,	40		}}, //Exaust gas temperature
//					{.name="IC In temperature: $3.0f""\xB0""C",			.udsParamId={23,	23		}}, //Intercooler input  air temperature
//					{.name="IC Out temperature: $3.0f""\xB0""C",		.udsParamId={22,	22		}}, //Intercooler output air temperature
					{.name="M/A oil temperature:|$3.0f""\xB0""C",		.udsParamId={32,	32		}}, //Multiair Module Oil Temperature
//					{.name="A/T temperature: $3.0f""\xB0""C",			.udsParamId={33,	33		}}, //Gearbox Temperature
//					{.name="Water temperature: $3.0f""\xB0""C",			.udsParamId={42,	42		}}, //water temperature
//					{.name="Oil temperature: $3.0f""\xB0""C",			.udsParamId={30,	30		}}, //Oil Temperature
//					{.name="Oil quantity: $1.2fL",						.udsParamId={28,	28		}}, //Oil Quantity
//					{.name="Oil level: $2.1fmm",						.udsParamId={89,	89		}}, // @netzmark: Oil level
//					{.name="Oil quality: $3.0f%",						.udsParamId={31,	31		}}, //Oil Quality
//					{.name="Oil pressure: $1.2fbar",					.udsParamId={29,	29		}}, //Oil Pressure
					{.name="A/C pressure: $2.2fbar",					.udsParamId={36,	36		}}, //Air Conditioner Pressure
					{.name="RAIL pressure: $4.0fbar",					.udsParamId={83,	83		}}, //NEW: Rail pressure
					{.name="Boost pressure: $2.1fbar",					.udsParamId={25,	25		}}, //Boost Pressure calculated from Absolute pressure
					{.name="Boost abs. press: $2.1fbar",				.udsParamId={24,	24		}}, //Boost Absolute Pressure
					{.name="Actual speed: $3.0fkm/h",					.udsParamId={7,		7		}}, //Speed
					{.name="0-100km/h: $2.2fs",							.udsParamId={9,		9		}}, //0-100km/h time statistic
					{.name="100-200km/h: $2.2fs",						.udsParamId={10,	10		}}, //100-200km/h time statistic
					{.name="Best 0-100km/h: $2.2fs",					.udsParamId={11,	11		}}, //0-100km/h Best time statistic
					{.name="Best 100-200km/h: $2.2fs",					.udsParamId={12,	12		}}, //100-200km/h Best time statistic
					{.name="GPF clogging: $3.0f%",						.udsParamId={55,	55		}}, //NEW: DPF clogging percentage
					{.name="Actual gear: $enum",						.udsParamId={6,		6		}}, //Current Gear
					{.name="Seatbelt alarm: $enum",						.udsParamId={13,	13		}}, //SeatBelt Alarm
					{.name="Engine time ON: $6.0fm",					.udsParamId={37,	37		}}, //Time Since engine on
					{.name="Last programmed: $6.0fkm",					.udsParamId={27,	27		}}, //distance since last time odometer was zeroized
					{.name="Pedal Map: $enum",							.udsParamId={17,	17		}}, //selected Pedal Map
					{.name="BrakePedal: $3.0f%",						.udsParamId={18,	18		}}, //Brake pedal press percentage (0x107) //brake in show params 10/10/2026
					{.name="RAM: $5.0fB",								.udsParamId={16,	16		}}, //Free RAM
					{.name="IBS temp: 19:$3.0fC, 21:$3.0fC",			.udsParamId={96,	97		}}, //IBS to test
//					{.name="Engine power: $3.1fHp",						.udsParamId={1,		1		}}, //Power
//					{.name="Engine torque: $3.0fNm",					.udsParamId={2,		2		}}, //Torque
//					{.name="Oil: $1.1fbar, Water: $3.0f""\xB0""C",		.udsParamId={0,		42		}}, //param couple: OIL pressure and Water Temp.
//					{.name="OVER RPM: $3.1fsec",						.udsParamId={38,	38		}}, //elapsed time in engine overspeed condition
//					{.name="OVER RPM: $6.0f",							.udsParamId={39,	39		}}, //number of times of engine overspeed condition
//					{.name="Knock sensore voltage: $4.3fmV",			.udsParamId={43,	43		}}, //head knock sensor voltage
//					{.name="Key ID: $4.0f",								.udsParamId={44,	44		}}, //inserted Key ID
//					{.name="1. Spark advance $1.2fdeg",					.udsParamId={45,	45		}}, //Cylinder correction
//					{.name="2. Spark advance $1.2fdeg",					.udsParamId={46,	46		}}, //Cylinder correction
//					{.name="3. Spark advance $1.2fdeg",					.udsParamId={47,	47		}}, //Cylinder correction
//					{.name="4. Spark advance $1.2fdeg",					.udsParamId={48,	48		}}, //Cylinder correction
//					{.name="Drive style: $enum",						.udsParamId={15,	15		}}, //Drive Style
//					{.name={'T', 'Y', 'R', 'E', ' ', 'R', 'F', ':', ' ',},              .reqId=0x18DAC7F1,  .reqLen=4,  .reqData=SWAP_UINT32(0x022240B3),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}                        }, // LIMITE BYTE
//					{.name={'T', 'Y', 'R', 'E', ' ', 'R', 'R', ':', ' ',},              .reqId=0x18DAC7F1,  .reqLen=4,  .reqData=SWAP_UINT32(0x022230B4),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}                        }, // LIMITE BYTE
//					{.name={'T', 'Y', 'R', 'E', ' ', 'L', 'F', ':', ' ',},              .reqId=0x18DAC7F1,  .reqLen=4,  .reqData=SWAP_UINT32(0x022240B2),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}                        }, // LIMITE BYTE
//					{.name={'T', 'Y', 'R', 'E', ' ', 'L', 'F', ':', ' ',},              .reqId=0x18DAC7F1,  .reqLen=4,  .reqData=SWAP_UINT32(0x022240B1),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}                        }, // LIMITE BYTE
// unit grams/km (wrong?)			{.name={'P','A','R','T','I','C','U','L','.', ':',' ',},				.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032218AA),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0,001,			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'g','/','k','m'}					}, // GRAMMI PER KM
// just to print stuff for debug:	{.name={'D',},														.reqId=0x1F,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //debug string

				},{ //diesel
						{.name="Power: $3.1fHp, $3.0fNm",					.udsParamId={1,		2		}}, //param couple: PWR and Torque
						{.name="Oil: $1.2fbar, Water: $3.0f""\xB0""C",		.udsParamId={0,		68		}}, //param couple: OIL pressure and Water Temp.
						{.name="Oil: $1.2fbar, $3.0f""\xB0""C",				.udsParamId={0,		5		}}, //param couple: OIL pressure and Oil Temp.
						{.name="Oil: $3.0f""\xB0""C, Water: $3.0f""\xB0""C",.udsParamId={5,		68		}}, //param couple: OIL temp. and Water Temp.
						{.name="Oil: $2.0fmm, $3.0f%",						.udsParamId={64,	63		}}, //param couple: OIL level and Oil Quality
						{.name="Battery: $3.0f%, $3.1fA",					.udsParamId={3,		4		}}, //param couple: BAT State Of Charge and current
						{.name="Battery: $2.1fV, $3.1fA",					.udsParamId={62,	4		}}, //param couple: BAT voltage and current
						{.name="Battery: $2.1fV, SoC: $3.0f%",				.udsParamId={62,	3		}}, //NEW param couple: BAT voltage and State Of Charge
						{.name="Full Charge: OFF|Bat: $2.1fV",				.udsParamId={241,   241		}}, // @netzmark: Full charge locked and VBAT-UDS
						{.name="DPF clogging: $3.0f% $3.0f""\xB0""C",		.udsParamId={55,	56		}}, //param couple: DPF clogging percentage and temperature
						{.name="Regen status $3.0f% $3.0f""\xB0""C",		.udsParamId={57,	56		}}, //param couple: DPF regeneration progress percentage and temperature
						{.name="Engine power: $3.1fHp",						.udsParamId={1,		1		}}, //Power
						{.name="Engine torque: $3.0fNm",					.udsParamId={2,		2		}}, //Torque
						{.name="DPF clogging $3.0f%",						.udsParamId={55,	55		}}, //DPF clogging percentage
						{.name="DPF temperature: $3.0f""\xB0""C",			.udsParamId={56,	56		}}, //DPF Temperature
						{.name="DPF regen. status: $3.0f%",					.udsParamId={57,	57		}}, //DPF regeneration progress percentage
						{.name="Regeneration: $enum",						.udsParamId={8,		8		}}, //DPF regeneration type
						{.name="Last regeneration: $5.0fkm",				.udsParamId={58,	58		}}, //DPF last regeneration distance in km
						{.name="NR. of regens: $5.0f",						.udsParamId={59,	59		}}, //DPF total number of regenerations
						{.name="Mean regen distance: $5.0fkm",				.udsParamId={60,	60		}}, //DPF mean regeneration distance in km
						{.name="Mean regen duration: $3.0fmin",				.udsParamId={61,	61		}}, //DPF mean regeneration duration in minutes
						{.name="Battery voltage: $2.1fV",					.udsParamId={62,	62		}}, //Battery Voltage
						{.name="Battery SoC: $3.0f%",						.udsParamId={3,		3		}}, //Battery State Of Charge percentage
						{.name="Battery current: $3.1fA",					.udsParamId={4,		4		}}, //Battery current
						{.name="Oil quality: $3.0f%",						.udsParamId={63,	63		}}, //Oil Quality
						{.name="Oil temperature: $3.0f""\xB0""C",			.udsParamId={5,		5		}}, //Oil temperature
						{.name="Oil pressure: $1.2fbar",					.udsParamId={0,		0		}}, //Oil pressure
						{.name="Oil quantity: $2.0fmm",						.udsParamId={64,	64		}}, //Oil quantity in mm
						{.name="Adblue quantity: $2.1fL",					.udsParamId={65,	65		}}, //?// Adblue quantity in Liters
						{.name="Adblue quantity: $3.0f%",					.udsParamId={66,	66		}}, //?// Adblue quantity in percentage
						{.name="Gearbox temperature: $3.0f""\xB0""C",		.udsParamId={33,	33		}}, //gearbox temperature
						{.name="Exh. gas temperature: $3.0f""\xB0""C",		.udsParamId={67,	67		}}, //exhaust gas temperature (turbo input)
						{.name="Actual gear: $enum",						.udsParamId={6,		6		}}, //current gear
						{.name="Water temperature: $3.0f""\xB0""C",			.udsParamId={68,	68		}}, //water temperature
						{.name="EGR command $3.0f%",						.udsParamId={73,	73		}}, //EGR command
						{.name="EGR status $3.0f%",							.udsParamId={74,	74		}}, //?// EGR status
						{.name="Turbo pressure req. $2.1fbar",				.udsParamId={76,	76		}}, //?// Turbo Request pressure
						{.name="Turbo request: $3.0f%",						.udsParamId={77,	77		}}, //Turbo Request percentage
						{.name="Turbo temperature: $3.0f""\xB0""C",			.udsParamId={78,	78		}}, //Turbo temperature
						{.name="Turbo pressure: $2.2fbar",					.udsParamId={79,	79		}}, //?// Turbo pressure
						{.name="Turbo percentage: $3.0f%",					.udsParamId={80,	80		}}, //Turbo percentage
						{.name="Boost pressure req.: $1.2fbar",				.udsParamId={81,	81		}}, //?// Boost Request pressure
						{.name="Boost sensore voltage $1.2fV",				.udsParamId={82,	82		}}, //Boost sensor voltage
						{.name="RAIL pressure: $4.2fbar",					.udsParamId={83,	83		}}, //Rail pressure
						{.name="Diesel temperature: $3.0f""\xB0""C",		.udsParamId={84,	84		}}, //Diesel temperature
						{.name="Last distance: $6.0fkm",					.udsParamId={85,	85		}}, //Distance in km since last odometer reset
						{.name="A/C pressure: $2.2fbar",					.udsParamId={86,	86		}}, //Air conditioner pressure
						{.name="Fuel consume: $2.2fL/h",					.udsParamId={87,	87		}}, //Fuel Consume
						{.name="Debimeter temp.:$3.0f""\xB0""C",			.udsParamId={88,	88		}}, //?// Debimeter temperature
						{.name="Actual speed: $3.0fkm/h",					.udsParamId={7,		7		}}, //speed
						{.name="Seatbelt alarm: $enum",						.udsParamId={13,	13		}}, //Seatbelt Alarm Status
						{.name="0-100km/h: $2.2fs",							.udsParamId={9,		9		}}, //0-100km/h time statistic
						{.name="100-200km/h: $2.2fs",						.udsParamId={10,	10		}}, //100-200km/h time statistic
						{.name="Best 0-100km/h: $2.2fs",					.udsParamId={11,	11		}}, //0-100km/h Best time statistic
						{.name="Best 100-200km/h: $2.2fs",					.udsParamId={12,	12		}}, //100-200km/h Best time statistic
						{.name="Drive style: $enum",						.udsParamId={15,	15		}}, //Drive Style
						{.name="Pedal Map: $enum",							.udsParamId={17,	17		}}, //selected Pedal Map
						{.name="BrakePedal: $3.0f%",						.udsParamId={18,	18		}}, //Brake pedal press percentage (0x107) //brake in show params 10/10/2026
						{.name="RAM: $5.0fB",								.udsParamId={16,	16		}}, //Free RAM
//								{.name={'F','-','L',' ','T','I','R','E',':',' ',},					.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B1),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						},
//								{.name={'F','-','R',' ','T','I','R','E',':',' ',},					.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B2),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						},
//								{.name={'R','-','L',' ','T','I','R','E',':',' ',},					.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B3),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						},
//								{.name={'R','-','R',' ','T','I','R','E',':',' ',},					.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B4),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						},
//may be not received			{.name={'E','G','R',' ','C','M','D','1',':',},						.reqId=0x18DB33F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322012C),	.replyId=0x18DBF133,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.3921568627,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							},
//sometimes wrong value			{.name={'E','G','R',' ','M','E','A','S','.', ':',' ',},				.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322189C),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=-32767,	.replyScale=0.00305185095,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							},
//wrong value 43520g			{.name={'P','A','R','T','I','C','U','L','.', ':',' ',},				.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032218AA),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'g',}							},
//may be not received			{.name={'T','U','R','B','O','1',':',},								.reqId=0x18DB33F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03220175),	.replyId=0x18DBF133,	.replyLen=2,	.replyOffset=5,	.replyValOffset=0,		.replyScale=0.1,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						},
//may be not received			{.name={'T','U','R','B','O','4',':',},								.reqId=0x18DB33F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322010B),	.replyId=0x18DBF133,	.replyLen=1,	.replyOffset=0,	.replyValOffset=-100,	.replyScale=0.01,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					},
//stuck to 3,18V				{.name={'T','U','R','B','O','5',':',},								.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221936),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.0001,			.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'V',}							},
//may be not received			{.name={'F','U','E','L',':',' ',},									.reqId=0x18DB33F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03220123),	.replyId=0x18DBF133,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=10,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'k','P','a',}					},
//just to print stuff for debug:{.name={'D',},														.reqId=0x1F,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //debug string
				}
	};

	// @netzmark - Automatic calculation of single_uds_params_array size
	// to memory: if we will increase 100 records so need increase the value in the uds_parameters.h #define MAX_UDS_PARAMS 100

	//const	uds_param_single_element single_uds_params_array[100]={
	const	uds_param_single_element single_uds_params_array[MAX_UDS_PARAMS]={
		{.reqId=0x10,		.reqLen=4,  .reqData=SWAP_UINT32(0x00000000),	.replyId=0x000004B2,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.1,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //0		oil pressure
		{.reqId=0x11,	    .reqLen=4,	.reqData=SWAP_UINT32(0x00000000),   .replyId=0x000000FB,	.replyLen=2,	.replyOffset=0,	.replyValOffset=-500,	.replyScale=0.000142378,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'C','V',}						}, //1		power
		{.reqId=0x12,	    .reqLen=4,	.reqData=SWAP_UINT32(0x00000000),   .replyId=0x000000FB,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,				.replyScaleOffset=-500,	.replyDecimalDigits=0,	.replyMeasurementUnit={'N','m',}						}, //2		torque
		{.reqId=0x13,		.reqLen=4,  .reqData=SWAP_UINT32(0x00000000),	.replyId=0x0000041A,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //3		Battery percentage ECM
		{.reqId=0x14,		.reqLen=4,  .reqData=SWAP_UINT32(0x00000000),	.replyId=0x0000041A,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.1,			.replyScaleOffset=-250,	.replyDecimalDigits=2,	.replyMeasurementUnit={'A',}							}, //4		battery current
		{.reqId=0x15,		.reqLen=4,  .reqData=SWAP_UINT32(0x00000000),	.replyId=0x000004B2,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=1,				.replyScaleOffset=-40,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						}, //5		oil temperature

		{.reqId=0x17,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x000002EF,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //6		current gear
		{.reqId=0x18,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000101,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.0625,			.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'k','m','/','h', }				}, //7		speed
		{.reqId=0x19,		.reqLen=4,  .reqData=SWAP_UINT32(0x00000000),	.replyId=0x000005AE,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //8		DPF Regeneration type
		{.reqId=0x1A,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //9		statistic 0/100
		{.reqId=0x1B,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //10		statistic 100/200
		{.reqId=0x1C,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //11		best statistic 0/100
		{.reqId=0x1D,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //12		best statistic 100/200
		{.reqId=0x1E,		.reqLen=4,	.reqData=SWAP_UINT32(0x032255A0),	.replyId=0x18DAF160,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //13		seat belt alarm
		{.reqId=0x1F,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'s', }							}, //14		debug string
		{.reqId=0x20,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={' ', }							}, //15		Drive Style
		{.reqId=0x21,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'B', }							}, //16		Free RAM
		{.reqId=0x22,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ', }							}, //17		Selected Pedal Map
		{.reqId=0x23,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'%', }							}, //18		Brake Pedal Press (do not use because it resides on C2, and not available on C1. if required reuse this record for something else)
		{.reqId=0x24,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'B', }							}, //19		byte2 of 41A
		{.reqId=0x25,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000000,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'B', }							}, //20		byte3 of 41A
		{.reqId=0x26,		.reqLen=4,	.reqData=SWAP_UINT32(0x00000000),	.replyId=0x00000424,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0, 	.replyMeasurementUnit={'%',	} 							}, //21 	SoC from BCM (0x424)																																																																						}, //21
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221935),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=-40,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C', }						}, //22		intercooler air out (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03223A58),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=-40,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C', }						}, //23		intercooler air in (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322195A),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=-1,     .replyScale=0.001,          .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={'B','A','R'}						}, //24		boost absolute pressure (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322195A),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=-1,     .replyScale=0.001,          .replyScaleOffset=-1,   .replyDecimalDigits=1,  .replyMeasurementUnit={'B','A','R'}						}, //25		boost pressure extracted from absolute pressure (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221936),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.0001,			.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'V',}							}, //26		turbo (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03222002),	.replyId=0x18DAF110,	.replyLen=3,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.1,			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'k','m',}						}, //27		odometer last (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03223A41),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.001,          .replyScaleOffset=0,    .replyDecimalDigits=3,	.replyMeasurementUnit={'L',},							}, //28		oil quantity (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322130A),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.039215686,    .replyScaleOffset=0,    .replyDecimalDigits=2,  .replyMeasurementUnit={'B','a','r',}					}, //29		oil pressure (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221302),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=1, .replyValOffset=0,      .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=0,  .replyMeasurementUnit={0xB0,'C',}						}, //30		oil temperature (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03223813),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.0015259022,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //31		oil quality (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322198E),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=0,    	.replyScale=0.0625,         .replyScaleOffset=-40,  .replyDecimalDigits=2,  .replyMeasurementUnit={0xB0,'C',}						}, //32		multiair module oil temperature (gasoline)
		{.reqId=0x18DA18F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x032204FE),   .replyId=0x18DAF118,    .replyLen=1,    .replyOffset=0, .replyValOffset=-40,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}						}, //33		gearbox temperature
		{.reqId=0x18DA40F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221005),	.replyId=0x18DAF140,	.replyLen=2,	.replyOffset=1,	.replyValOffset=0,  	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //34		battery percentage BCM (gasoline)
		{.reqId=0x18DA40F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221004),   .replyId=0x18DAF140,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.1,            .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={'V',}							}, //35		battery voltage (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322192F),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.01,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //36		air conditioner pressure (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221009),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.25,           .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={'m',}                            }, //37		time since engine ON (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03222006),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.01,           .replyScaleOffset=0,    .replyDecimalDigits=2,  .replyMeasurementUnit={'s',}							}, //38		time spent in engine overspeed (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03222004),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=0,  .replyMeasurementUnit={' ',}							}, //39		engine overspeed number of times (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x032218BA),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=5,           	.replyScaleOffset=-50,  .replyDecimalDigits=0,  .replyMeasurementUnit={0xB0,'C',}                       }, //40		exhaust gas temperature (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221837),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,    	.replyScale=5,              .replyScaleOffset=-50,  .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C',}                       }, //41		Catalytic sensor temperature (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221003),	.replyId=0x18DAF110,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,			    .replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //42		Water temperature (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221841),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.125,          .replyScaleOffset=0,    .replyDecimalDigits=3,  .replyMeasurementUnit={'m','V',}						}, //43		head knock (gasoline)
		{.reqId=0x18DA40F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03220131),   .replyId=0x18DAF140,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=0,  .replyMeasurementUnit={' ',}							}, //44		Key ID (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322186C),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.0625,         .replyScaleOffset=0,    .replyDecimalDigits=3,  .replyMeasurementUnit={'d','e','g',}                    }, //45		cylinder1 correction (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322186D),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.0625,         .replyScaleOffset=0,    .replyDecimalDigits=3,  .replyMeasurementUnit={'d','e','g',}					}, //46		cylinder2 correction (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322186E),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.0625,         .replyScaleOffset=0,    .replyDecimalDigits=3,  .replyMeasurementUnit={'d','e','g',}					}, //47		cylinder3 correction (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322186F),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.0625,         .replyScaleOffset=0,    .replyDecimalDigits=3,  .replyMeasurementUnit={'d','e','g',}					}, //48		cylinder4 correction (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x032218F0),   .replyId=0x18DAF110,    .replyLen=1,    .replyOffset=0, .replyValOffset=0,      .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=0,  .replyMeasurementUnit={' ',}							}, //49		drive style selector position (gasoline)
		{.reqId=0x18DAC7F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x022240B3),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}						}, //50		front right tyre pressure (not implemented now)
		{.reqId=0x18DAC7F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x022230B4),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}						}, //51		rear right tyre pressure (not implemented now)
		{.reqId=0x18DAC7F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x022240B2),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}						}, //52		front left tyre pressure (not implemented now)
		{.reqId=0x18DAC7F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x022240B1),   .replyId=0x18DAF1C7,    .replyLen=1,    .replyOffset=4, .replyValOffset=-50,    .replyScale=1,              .replyScaleOffset=0,    .replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C'}						}, //53		rear left tyre pressure (not implemented now)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032218AA),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0,001,			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'g','/','k','m'}					}, //54		particulate (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032218E4),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.015259022,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //55		DPF clogging percentage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x032218DE),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //56		DPF temperature (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322380B),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.001525902,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //57		DPF regeneration progress percentage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03223807),	.replyId=0x18DAF110,	.replyLen=3,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.1,			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'k','m',}						}, //58		last regeneration (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x032218A4),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,  			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //59		total regenerations number (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03223809),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,  			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'k','m',}						}, //60		mean regeneration (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322380A),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.01666666666,	.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'m','i','n',}					}, //61		mean regeneration duration (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03221955),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.0005,			.replyScaleOffset=0,	.replyDecimalDigits=3,	.replyMeasurementUnit={'V',}							}, //62		battery voltage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x03223813),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.0015259022,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //63		oil quality (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322194E),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.1,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'m','m',}						}, //64		oil level [mm in oil pan (50-70mmm)] (diesel)
		{.reqId=0x18DA01F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322D930),	.replyId=0x18DAF101,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.00097676774,	.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'L',}							}, //65		adblue level in liters (diesel)
		{.reqId=0x18DA01F1,	.reqLen=4,  .reqData=SWAP_UINT32(0x0322D97C),	.replyId=0x18DAF101,	.replyLen=1,	.replyOffset=0,	.replyValOffset=0,  	.replyScale=0.390625,		.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'%',}							}, //66		adblue level in % (diesel)
		{.reqId=0x18DA10F1, .reqLen=4,  .reqData=SWAP_UINT32(0x03223836),   .replyId=0x18DAF110,    .replyLen=2,    .replyOffset=0, .replyValOffset=0,      .replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,  .replyMeasurementUnit={0xB0,'C',}                       }, //67		exhaust gas temperature (turbo input) (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221003),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //68		water temperature (diesel)
		{.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B1),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						}, //69		from left tire temperature (not implemented) (diesel)
		{.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B2),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						}, //70		front right tire temperature (diesel)
		{.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B3),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						}, //71		rear left tire temperature (diesel)
		{.reqId=0x18DAC7F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032240B4),	.replyId=0x18DAF1C7,	.replyLen=1,	.replyOffset=4, .replyValOffset=-50,	.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={0xB0,'C',}						}, //72		rear right tire temperature (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322189B),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=-32767,	.replyScale=0.00305185095,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //73		EGR command (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322189A),	.replyId=0x18DAF110,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.1953125,		.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //74		EGR status (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322189C),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=-32767,	.replyScale=0.00305185095,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //75		EGR measured - sometimes shows wrong value - not used (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221942),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.000030517578,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //76		Turbo request pressure (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322189F),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.00152590219,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //77		Turbo request percentage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221935),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //78		Turbo temperature (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322195A),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=-32768, .replyScale=0.001,			.replyScaleOffset=-1,	.replyDecimalDigits=2,	.replyMeasurementUnit={'b','a','r',}					}, //79		Turbo Pressure (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x032218A0),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.00152590219,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'%',}							}, //80		Turbo percentage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221959),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=-32768,	.replyScale=0.001,			.replyScaleOffset=-1,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //81		Boost pressure Request  (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322195B),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.0001,			.replyScaleOffset=0,	.replyDecimalDigits=2,	.replyMeasurementUnit={'V',}							}, //82		Boost sensor voltage (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221947),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.05,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //83		Rail pressure (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221900),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //84		Diesel temperature (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03222002),	.replyId=0x18DAF110,	.replyLen=3,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.1,			.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'k','m',}						}, //85		Odometer Last (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322192F),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.01,			.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'b','a','r',}					}, //86		Air Conditioner pressure (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03221942),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.0000394789,	.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'L','/','h',}					}, //87		Fuel consume (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x0322193F),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=0.02,			.replyScaleOffset=-40,	.replyDecimalDigits=1,	.replyMeasurementUnit={0xB0,'C',}						}, //88		Debimeter temperature (diesel)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03223A48),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=0.03125,		.replyScaleOffset=0,	.replyDecimalDigits=1,	.replyMeasurementUnit={'m','m',}						}, //89		@netzmark: Oil level in mm (gasoline)
		{.reqId=0x18DA10F1, .reqLen=4,	.reqData=SWAP_UINT32(0x03222805),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //90		@netzmark: Total misfire (gasoline)
		{.reqId=0x18DA10F1,	.reqLen=4,	.reqData=SWAP_UINT32(0x03222801),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0,	.replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //91		@netzmark: Cyl 1 misfire (gasoline)
		{.reqId=0x18DA10F1, .reqLen=4,	.reqData=SWAP_UINT32(0x03222802),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //92		@netzmark: Cyl 2 misfire (gasoline)
		{.reqId=0x18DA10F1, .reqLen=4,	.reqData=SWAP_UINT32(0x03222803),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //93		@netzmark: Cyl 3 misfire (gasoline)
		{.reqId=0x18DA10F1, .reqLen=4,	.reqData=SWAP_UINT32(0x03222804),	.replyId=0x18DAF110,	.replyLen=2,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={' ',}							}, //94		@netzmark: Cyl 4 misfire (gasoline)
		{.reqId=0x18DA10F1, .reqLen=4, 	.reqData=SWAP_UINT32(0x032219BD),	.replyId=0x18DAF110,	.replyLen=1,	.replyOffset=0, .replyValOffset=0,		.replyScale=1,				.replyScaleOffset=0,	.replyDecimalDigits=0,	.replyMeasurementUnit={'%',}							}, //95		@netzmark: battery percentage from ECM (gasoline)
		{.reqId=0x18DA40F1, .reqLen=4, 	.reqData=SWAP_UINT32(0x03221005), 	.replyId=0x18DAF140, 	.replyLen=1,	.replyOffset=2, .replyValOffset=-60,	.replyScale=1,				.replyScaleOffset=0, 	.replyDecimalDigits=0, 	.replyMeasurementUnit={'C',}							}, //96		@netzmark: IBS battery temperature
		{.reqId=0x18DA40F1, .reqLen=4, 	.reqData=SWAP_UINT32(0x03221005), 	.replyId=0x18DAF140, 	.replyLen=1, 	.replyOffset=10,.replyValOffset=-40, 	.replyScale=1, 				.replyScaleOffset=0, 	.replyDecimalDigits=0, 	.replyMeasurementUnit={'C',}							}, //97 	@netzmark: IBS battery temperature MY21 test

	};

	const char* dpfRegenEnumStrings[] = {
	    "NONE      ",
	    "DPF LO    ",
		"DPF HI    ",
		"NSC De-NOx",
		"NSC De-SOx",
		"SCR HeatUp",
		"NONE.     ",
		"?         "
	};

	const char* setbeltEnumStrings[] = {
	    "ON ",
	    "OFF",
		" ? "
	};

	const uint8_t gearArray[11]={'N','1','2','3','4','5','6','R','7','8','9'};

	const char* speedStatisticEnumStrings[] = {
		"MISSED ",
		"GO     ",
		"?      "
	};
#endif
