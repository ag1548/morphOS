#pragma once

enum SCAN_CODE_SET_1_PRESSED : unsigned char {
     ESCAPE_PRESSED              = 0x01,
     ONE_1_PRESSED               = 0x02,
     TWO_2_PRESSED               = 0x03,
     THREE_3_PRESSED             = 0x04,
     FOUR_4_PRESSED              = 0x05,
     FIVE_5_PRESSED              = 0x06,
     SIX_6_PRESSED               = 0x07,
     SEVEN_7_PRESSED             = 0x08,
     EIGHT_8_PRESSED             = 0x09,
     NINE_9_PRESSED              = 0x0A,
     ZERO_0_PRESSED              = 0x0B,
     MINUS_PRESSED               = 0x0C,
     EQUALS_PRESSED              = 0x0D,
     BACKSPACE_PRESSED           = 0x0E,
     TAB_PRESSED                 = 0x0F,
     Q_PRESSED                   = 0x10,
     W_PRESSED                   = 0x11,
     E_PRESSED                   = 0x12,
     R_PRESSED                   = 0x13,
     T_PRESSED                   = 0x14,
     Y_PRESSED                   = 0x15,
     U_PRESSED                   = 0x16,
     I_PRESSED                   = 0x17,
     O_PRESSED                   = 0x18,
     P_PRESSED                   = 0x19,
     OPEN_BRACKET_PRESSED        = 0x1A,
     CLOSE_BRACKET_PRESSED       = 0x1B,
     ENTER_PRESSED               = 0x1C,
     LEFT_CONTROL_PRESSED        = 0x1D,
     A_PRESSED                   = 0x1E,
     S_PRESSED                   = 0x1F,
     D_PRESSED                   = 0x20,
     F_PRESSED                   = 0x21,
     G_PRESSED                   = 0x22,
     H_PRESSED                   = 0x23,
     J_PRESSED                   = 0x24,
     K_PRESSED                   = 0x25,
     L_PRESSED                   = 0x26,
     SEMICOLON_PRESSED           = 0x27,
     SINGLE_QUOTE_PRESSED        = 0x28,
     BACK_TICK_PRESSED           = 0x29,
     LEFT_SHIFT_PRESSED          = 0x2A,
     BACKSLASH_PRESSED           = 0x2B,
     Z_PRESSED                   = 0x2C,
     X_PRESSED                   = 0x2D,
     C_PRESSED                   = 0x2E,
     V_PRESSED                   = 0x2F,
     B_PRESSED                   = 0x30,
     N_PRESSED                   = 0x31,
     M_PRESSED                   = 0x32,
     COMMA_PRESSED               = 0x33,
     PERIOD_PRESSED              = 0x34,
     FORWARDSLASH_PRESSED        = 0x35,
     RIGHT_SHIFT_PRESSED         = 0x36,
     KEYPAD_STAR_PRESSED         = 0x37,
     LEFT_ALT_PRESSED            = 0x38,
     SPACE_PRESSED               = 0x39,
     CAPSLOCK_PRESSED            = 0x3A,
     F1_PRESSED                  = 0x3B,
     F2_PRESSED                  = 0x3C,
     F3_PRESSED                  = 0x3D,
     F4_PRESSED                  = 0x3E,
     F5_PRESSED                  = 0x3F,
     F6_PRESSED                  = 0x40,
     F7_PRESSED                  = 0x41,
     F8_PRESSED                  = 0x42,
     F9_PRESSED                  = 0x43,
     F10_PRESSED                 = 0x44,
     NUMBERLOCK_PRESSED          = 0x45,
     SCROLLLOCK_PRESSED          = 0x46,
     KEYPAD_7_PRESSED            = 0x47,
     KEYPAD_8_PRESSED            = 0x48,
     KEYPAD_9_PRESSED            = 0x49,
     KEYPAD_MINUS_PRESSED        = 0x4A,
     KEYPAD_4_PRESSED            = 0x4B,
     KEYPAD_5_PRESSED            = 0x4C,
     KEYPAD_6_PRESSED            = 0x4D,
     KEYPAD_PLUS_PRESSED         = 0x4E,
     KEYPAD_1_PRESSED            = 0x4F,
     KEYPAD_2_PRESSED            = 0x50,
     KEYPAD_3_PRESSED            = 0x51,
     KEYPAD_0_PRESSED            = 0x52,
     KEYPAD_PERIOD_PRESSED       = 0x53,
     F11_PRESSED                 = 0x57,
     F12_PRESSED                 = 0x58,
};

enum SCAN_CODE_SET_1_RELEASED : unsigned char {
 	ESCAPE_RELEASED              = 0x81;
 	ONE_1_RELEASED               = 0x82;
 	TWO_2_RELEASED               = 0x83;
 	THREE_3_RELEASED             = 0x84;
 	FOUR_4_RELEASED              = 0x85;
 	FIVE_5_RELEASED              = 0x86;
 	SIX_6_RELEASED               = 0x87;
 	SEVEN_7_RELEASED             = 0x88;
 	EIGHT_8_RELEASED             = 0x89;
 	NINE_9_RELEASED              = 0x8A;
 	ZERO_0_RELEASED              = 0x8B;
 	MINUS_RELEASED               = 0x8C;
 	EQUALS_RELEASED              = 0x8D;
 	BACKSPACE_RELEASED           = 0x8E;
 	TAB_RELEASED                 = 0x8F;
 	Q_RELEASED                   = 0x90;
 	W_RELEASED                   = 0x91;
 	E_RELEASED                   = 0x92;
 	R_RELEASED                   = 0x93;
 	T_RELEASED                   = 0x94;
 	Y_RELEASED                   = 0x95;
 	U_RELEASED                   = 0x96;
 	I_RELEASED                   = 0x97;
 	O_RELEASED                   = 0x98;
 	P_RELEASED                   = 0x99;
 	OPEN_BRACKET_RELEASED        = 0x9A;
 	CLOSE_BRACKET_RELEASED       = 0x9B;
 	ENTER_RELEASED               = 0x9C;
 	LEFT_CONTROL_RELEASED        = 0x9D;
 	A_RELEASED                   = 0x9E;
 	S_RELEASED                   = 0x9F;
 	D_RELEASED                   = 0xA0;
 	F_RELEASED                   = 0xA1;
 	G_RELEASED                   = 0xA2;
 	H_RELEASED                   = 0xA3;
 	J_RELEASED                   = 0xA4;
 	K_RELEASED                   = 0xA5;
 	L_RELEASED                   = 0xA6;
 	SEMICOLON_RELEASED           = 0xA7;
 	SINGLE_QUOTE_RELEASED        = 0xA8;
 	BACK_TICK_RELEASED           = 0xA9;
 	LEFT_SHIFT_RELEASED          = 0xAA;
 	BACKSLASH_RELEASED           = 0xAB;
 	Z_RELEASED                   = 0xAC;
	X_RELEASED                   = 0xAD;
 	C_RELEASED                   = 0xAE;
 	V_RELEASED                   = 0xAF;
 	B_RELEASED                   = 0xB0;
 	N_RELEASED                   = 0xB1;
 	M_RELEASED                   = 0xB2;
 	COMMA_RELEASED               = 0xB3;
 	PERIOD_RELEASED              = 0xB4;
 	FORWARDSLASH_RELEASED        = 0xB5;
 	RIGHT_SHIFT_RELEASED         = 0xB6;
 	KEYPAD_STAR_RELEASED         = 0xB7;
 	LEFT_ALT_RELEASED            = 0xB8;
 	SPACE_RELEASED               = 0xB9;
 	CAPSLOCK_RELEASED            = 0xBA;
 	F1_RELEASED                  = 0xBB;
 	F2_RELEASED                  = 0xBC;
 	F3_RELEASED                  = 0xBD;
 	F4_RELEASED                  = 0xBE;
 	F5_RELEASED                  = 0xBF;
 	F6_RELEASED                  = 0xC0;
 	F7_RELEASED                  = 0xC1;
 	F8_RELEASED                  = 0xC2;
 	F9_RELEASED                  = 0xC3;
 	F10_RELEASED                 = 0xC4;
 	NUMBERLOCK_RELEASED          = 0xC5;
 	SCROLLLOCK_RELEASED          = 0xC6;
 	KEYPAD_7_RELEASED            = 0xC7;
 	KEYPAD_8_RELEASED            = 0xC8;
 	KEYPAD_9_RELEASED            = 0xC9;
 	KEYPAD_MINUS_RELEASED        = 0xCA;
 	KEYPAD_4_RELEASED            = 0xCB;
 	KEYPAD_5_RELEASED            = 0xCC;
 	KEYPAD_6_RELEASED            = 0xCD;
 	KEYPAD_PLUS_RELEASED         = 0xCE;
 	KEYPAD_1_RELEASED            = 0xCF;
 	KEYPAD_2_RELEASED            = 0xD0;
 	KEYPAD_3_RELEASED            = 0xD1;
 	KEYPAD_0_RELEASED            = 0xD2;
 	KEYPAD_PERIOD_RELEASED       = 0xD3;
 	F11_RELEASED                 = 0xD7;
 	F12_RELEASED                 = 0xD8;
};

//
//
// 0xE0,
// 0x10 	(multimedia) previous track pressed
//
// 0xE0,
// 0x19 	(multimedia) next track pressed
//
// 0xE0,
// 0x1C 	(keypad) enter pressed
// 0xE0,
// 0x1D 	right control pressed
//
// 0xE0,
// 0x20 	(multimedia) mute pressed
// 0xE0,
// 0x21 	(multimedia) calculator pressed
// 0xE0,
// 0x22 	(multimedia) play pressed
//
// 0xE0,
// 0x24 	(multimedia) stop pressed
//
// 0xE0,
// 0x2E 	(multimedia) volume down pressed
//
// 0xE0,
// 0x30 	(multimedia) volume up pressed
// 0xE0,
// 0x32 	(multimedia) WWW home pressed
//
// 0xE0,
// 0x35 	(keypad) / pressed
//
// 0xE0,
// 0x38 	right alt (or altGr) pressed
//
// 0xE0,
// 0x47 	home pressed
//
// 0xE0,
// 0x48 	cursor up pressed
// 0xE0,
// 0x49 	page up pressed
// 0xE0,
// 0x4B 	cursor left pressed
//
// 0xE0,
// 0x4D 	cursor right pressed
// 0xE0,
// 0x4F 	end pressed
//
// 0xE0,
// 0x50 	cursor down pressed
// 0xE0,
// 0x51 	page down pressed
// 0xE0,
// 0x52 	insert pressed
// 0xE0,
// 0x53 	delete pressed
//
// 0xE0,
// 0x5B 	left GUI pressed
//
// 0xE0,
// 0x5C 	right GUI pressed
// 0xE0,
// 0x5D 	"apps" pressed
// 0xE0,
// 0x5E 	(ACPI) power pressed
// 0xE0,
// 0x5F 	(ACPI) sleep pressed
//
// 0xE0,
// 0x63 	(ACPI) wake pressed
//
// 0xE0,
// 0x65 	(multimedia) WWW search pressed
// 0xE0,
// 0x66 	(multimedia) WWW favorites pressed
// 0xE0,
// 0x67 	(multimedia) WWW refresh pressed
//
// 0xE0,
// 0x68 	(multimedia) WWW stop pressed
// 0xE0,
// 0x69 	(multimedia) WWW forward pressed
// 0xE0,
// 0x6A 	(multimedia) WWW back pressed
// 0xE0,
// 0x6B 	(multimedia) my computer pressed
//
// 0xE0,
// 0x6C 	(multimedia) email pressed
// 0xE0,
// 0x6D 	(multimedia) media select pressed
//
// 0xE0,
// 0x90 	(multimedia) previous track released
//
// 0xE0,
// 0x99 	(multimedia) next track released
//
// 0xE0,
// 0x9C 	(keypad) enter released
// 0xE0,
// 0x9D 	right control released
//
// 0xE0,
// 0xA0 	(multimedia) mute released
// 0xE0,
// 0xA1 	(multimedia) calculator released
// 0xE0,
// 0xA2 	(multimedia) play released
//
// 0xE0,
// 0xA4 	(multimedia) stop released
//
// 0xE0,
// 0xAE 	(multimedia) volume down released
//
// 0xE0,
// 0xB0 	(multimedia) volume up released
// 0xE0,
// 0xB2 	(multimedia) WWW home released
//
// 0xE0,
// 0xB5 	(keypad) / released
//
// 0xE0,
// 0xB8 	right alt (or altGr) released
//
// 0xE0,
// 0xC7 	home released
//
// 0xE0,
// 0xC8 	cursor up released
// 0xE0,
// 0xC9 	page up released
// 0xE0,
// 0xCB 	cursor left released
//
// 0xE0,
// 0xCD 	cursor right released
// 0xE0,
// 0xCF 	end released
//
// 0xE0,
// 0xD0 	cursor down released
// 0xE0,
// 0xD1 	page down released
// 0xE0,
// 0xD2 	insert released
// 0xE0,
// 0xD3 	delete released
//
// 0xE0,
// 0xDB 	left GUI released
//
// 0xE0,
// 0xDC 	right GUI released
// 0xE0,
// 0xDD 	"apps" released
// 0xE0,
// 0xDE 	(ACPI) power released
// 0xE0,
// 0xDF 	(ACPI) sleep released
//
// 0xE0,
// 0xE3 	(ACPI) wake released
//
// 0xE0,
// 0xE5 	(multimedia) WWW search released
// 0xE0,
// 0xE6 	(multimedia) WWW favorites released
// 0xE0,
// 0xE7 	(multimedia) WWW refresh released
//
// 0xE0,
// 0xE8 	(multimedia) WWW stop released
// 0xE0,
// 0xE9 	(multimedia) WWW forward released
// 0xE0,
// 0xEA 	(multimedia) WWW back released
// 0xE0,
// 0xEB 	(multimedia) my computer released
//
// 0xE0,
// 0xEC 	(multimedia) email released
// 0xE0,
// 0xED 	(multimedia) media select released
//
// 0xE0,
// 0x2A,
// 0xE0,
// 0x37 	print screen pressed
//
// 0xE0,
// 0xB7,
// 0xE0,
// 0xAA 	print screen released
//
// 0xE1,
// 0x1D,
// 0x45,
// 0xE1,
// 0x9D,
// 0xC5 	pause pressed
