#ifndef RAM_H
#define RAM_H
#include "util.h"
union bits32_u { unsigned long all; struct { unsigned int b0:1; unsigned int b1:1; unsigned int b2:1; unsigned int b3:1; unsigned int b4:1; unsigned int b5:1; unsigned int b6:1; unsigned int b7:1; unsigned int b8:1; unsigned int b9:1; unsigned int b10:1; unsigned int b11:1; unsigned int b12:1; unsigned int b13:1; unsigned int b14:1; unsigned int b15:1; unsigned int b16:1; unsigned int b17:1; unsigned int b18:1; unsigned int b19:1; unsigned int b20:1; unsigned int b21:1; unsigned int b22:1; unsigned int b23:1; unsigned int b24:1; unsigned int b25:1; unsigned int b26:1; unsigned int b27:1; unsigned int b28:1; unsigned int b29:1; unsigned int b30:1; unsigned int b31:1; } bit; };
struct blk_C028_t { unsigned int m_C028; unsigned int r_C029[1]; float m_C02A; };
struct blk_C02C_t { unsigned int m_C02C; unsigned int r_C02D[3]; unsigned int m_C030; unsigned int m_C031; unsigned int m_C032; };
struct blk_C040_t { float m_C040; float m_C042; float m_C044; float m_C046; float m_C048; float m_C04A; float m_C04C; };
struct blk_C04E_t { float m_C04E; float m_C050; float m_C052; float m_C054; float m_C056; unsigned int m_C058; unsigned int r_C059[1]; float m_C05A; float m_C05C; float m_C05E; float m_C060; unsigned int m_C062; unsigned int m_C063; };
struct blk_C080_t { float m_C080; unsigned int r_C082[4]; float m_C086; unsigned int r_C088[4]; float m_C08C; unsigned int r_C08E[4]; float m_C092; unsigned int r_C094[4]; float m_C098; };
struct blk_C0C0_t { float m_C0C0; float m_C0C2; float m_C0C4; float m_C0C6; float m_C0C8; float m_C0CA; float m_C0CC; float m_C0CE; float m_C0D0; float m_C0D2; float m_C0D4; unsigned int r_C0D6[2]; float m_C0D8; float m_C0DA; float m_C0DC; unsigned int r_C0DE[2]; float m_C0E0; unsigned int r_C0E2[4]; float m_C0E6; float m_C0E8; float m_C0EA; };
struct blk_C100_t { float m_C100; float m_C102; float m_C104; unsigned int r_C106[10]; float m_C110; unsigned long m_C112; unsigned long m_C114; unsigned int r_C116[2]; unsigned int m_C118; unsigned int m_C119; unsigned int r_C11A[2]; unsigned int m_C11C; unsigned int r_C11D[1]; float m_C11E; float m_C120; float m_C122; float m_C124; float m_C126; float m_C128; float m_C12A; float m_C12C; float m_C12E; };
struct blk_C140_t { float m_C140; float m_C142; float m_C144; float m_C146; float m_C148; float m_C14A; float m_C14C; float m_C14E; float m_C150; float m_C152; float m_C154; float m_C156; float m_C158; float m_C15A; float m_C15C; float m_C15E; float m_C160; float m_C162; float m_C164; float m_C166; float m_C168; float m_C16A; float m_C16C; float m_C16E; float m_C170; float m_C172; unsigned int m_C174; };
struct blk_C192_t { float m_C192; float m_C194; float m_C196; float m_C198; };
struct blk_C19C_t { float m_C19C; unsigned int r_C19E[4]; float m_C1A2; unsigned int r_C1A4[4]; float m_C1A8; unsigned int r_C1AA[10]; float m_C1B4; };
struct blk_C1C0_t { int m_C1C0; unsigned int r_C1C1[2]; int m_C1C3; unsigned int r_C1C4[2]; int m_C1C6; unsigned int r_C1C7[2]; int m_C1C9; unsigned int r_C1CA[2]; int m_C1CC; unsigned int r_C1CD[2]; int m_C1CF; unsigned int r_C1D0[2]; int m_C1D2; unsigned int r_C1D3[2]; unsigned int m_C1D5; unsigned int r_C1D6[2]; int m_C1D8; unsigned int r_C1D9[2]; int m_C1DB; unsigned int r_C1DC[2]; int m_C1DE; unsigned int r_C1DF[5]; int m_C1E4; unsigned int r_C1E5[2]; int m_C1E7; unsigned int r_C1E8[2]; int m_C1EA; unsigned int r_C1EB[2]; int m_C1ED; unsigned int r_C1EE[2]; int m_C1F0; unsigned int r_C1F1[2]; unsigned int m_C1F3; unsigned int r_C1F4[2]; unsigned int m_C1F6; unsigned int r_C1F7[5]; };
struct blk_C208_t { float m_C208; float m_C20A; };
struct blk_C212_t { float m_C212; float m_C214; };
struct blk_C218_t { float m_C218; float m_C21A; float m_C21C; unsigned int r_C21E[2]; float m_C220; float m_C222; float m_C224; float m_C226; float m_C228; float m_C22A; float m_C22C; float m_C22E; unsigned int r_C230[2]; float m_C232; float m_C234; float m_C236; float m_C238; float m_C23A; };
struct blk_C240_t { float m_C240; float m_C242; float m_C244; float m_C246; float m_C248; float m_C24A; float m_C24C; float m_C24E; float m_C250; float m_C252; float m_C254; float m_C256; float m_C258; float m_C25A; float m_C25C; unsigned int m_C25E; unsigned int m_C25F; unsigned int m_C260; unsigned int m_C261; float m_C262; float m_C264; float m_C266; unsigned int r_C268[1]; unsigned int m_C269; unsigned int r_C26A[2]; float m_C26C; float m_C26E; unsigned int r_C270[2]; float m_C272; float m_C274; float m_C276; float m_C278; float m_C27A; float m_C27C; float m_C27E; };
struct blk_C280_t { float m_C280; unsigned int r_C282[2]; float m_C284; };
struct blk_C286_t { float m_C286; float m_C288; float m_C28A; float m_C28C; float m_C28E; float m_C290; float m_C292; unsigned int r_C294[2]; float m_C296; float m_C298; float m_C29A; float m_C29C; float m_C29E; float m_C2A0; float m_C2A2; float m_C2A4; unsigned int r_C2A6[2]; float m_C2A8; float m_C2AA; float m_C2AC; float m_C2AE; float m_C2B0; float m_C2B2; float m_C2B4; float m_C2B6; unsigned int r_C2B8[2]; float m_C2BA; float m_C2BC; float m_C2BE; };
struct blk_C2C0_t { float m_C2C0; float m_C2C2; float m_C2C4; float m_C2C6; float m_C2C8; unsigned int r_C2CA[2]; float m_C2CC; float m_C2CE; float m_C2D0; float m_C2D2; float m_C2D4; float m_C2D6; float m_C2D8; float m_C2DA; unsigned int r_C2DC[2]; float m_C2DE; float m_C2E0; float m_C2E2; float m_C2E4; float m_C2E6; };
struct blk_C304_t { float m_C304; float m_C306; float m_C308; float m_C30A; float m_C30C; float m_C30E; float m_C310; float m_C312; float m_C314; unsigned long m_C316; unsigned long m_C318; float m_C31A; unsigned int m_C31C; unsigned int m_C31D; unsigned int m_C31E; unsigned int m_C31F; float m_C320; float m_C322; float m_C324; float m_C326; float m_C328; float m_C32A; float m_C32C; float m_C32E; float m_C330; float m_C332; float m_C334; float m_C336; float m_C338; unsigned int r_C33A[2]; float m_C33C; float m_C33E; };
struct blk_C342_t { float m_C342; float m_C344; float m_C346; float m_C348; float m_C34A; float m_C34C; float m_C34E; float m_C350; };
struct blk_C740_t { float m_C740; float m_C742; float m_C744; float m_C746; float m_C748; float m_C74A; float m_C74C; unsigned int m_C74E; unsigned int m_C74F; };
struct blk_C75A_t { float m_C75A; float m_C75C; float m_C75E; float m_C760; float m_C762; };
struct blk_CB50_t { float m_CB50; float m_CB52; float m_CB54; float m_CB56; float m_CB58; float m_CB5A; float m_CB5C; float m_CB5E; float m_CB60; unsigned int r_CB62[2]; float m_CB64; float m_CB66; float m_CB68; float m_CB6A; float m_CB6C; float m_CB6E; float m_CB70; float m_CB72; float m_CB74; float m_CB76; float m_CB78; float m_CB7A; float m_CB7C; float m_CB7E; };
struct blk_CB80_t { unsigned int m_CB80; unsigned int m_CB81; };
struct blk_CB9C_t { unsigned int m_CB9C; unsigned int r_CB9D[3]; unsigned int m_CBA0; unsigned int r_CBA1[3]; unsigned int m_CBA4; unsigned int r_CBA5[3]; unsigned int m_CBA8; unsigned int r_CBA9[3]; unsigned int m_CBAC; unsigned int r_CBAD[2]; };
struct blk_CE6A_t { float m_CE6A; float m_CE6C; unsigned int m_CE6E; };
struct blk_CE70_t { float m_CE70; float m_CE72; unsigned int m_CE74; unsigned int m_CE75; unsigned int m_CE76; unsigned int r_CE77[3]; };
struct blk_CE80_t { unsigned int m_CE80; unsigned int m_CE81; unsigned int m_CE82; unsigned int m_CE83; unsigned int m_CE84; unsigned int m_CE85; unsigned int m_CE86; unsigned int m_CE87; unsigned int m_CE88; unsigned int m_CE89; unsigned int m_CE8A; unsigned int m_CE8B; };
struct blk_CE8C_t { unsigned int m_CE8C; unsigned int m_CE8D; unsigned int r_CE8E[4]; unsigned int m_CE92; unsigned int m_CE93; float m_CE94; unsigned int m_CE96; unsigned int m_CE97; unsigned int r_CE98[4]; unsigned int m_CE9C; unsigned int m_CE9D; float m_CE9E; unsigned int m_CEA0; unsigned int r_CEA1[1]; float m_CEA2; };
struct blk_CF92_t { union bits16_u m_CF92; union bits16_u m_CF93; union bits16_u m_CF94; union bits16_u m_CF95; union bits16_u m_CF96; union bits16_u m_CF97; union bits16_u m_CF98; union bits16_u m_CF99; };
struct blk_CF9A_t { unsigned int m_CF9A; unsigned int m_CF9B; float m_CF9C; float m_CF9E; float m_CFA0; float m_CFA2; float m_CFA4; float m_CFA6; float m_CFA8; unsigned int r_CFAA[2]; float m_CFAC; float m_CFAE; float m_CFB0; float m_CFB2; };
struct blk_CFFC_t { unsigned int m_CFFC; unsigned int r_CFFD[1]; union bits16_u m_CFFE; };
struct blk_D000_t { unsigned int m_D000; unsigned int r_D001[3]; float m_D004; float m_D006; float m_D008; float m_D00A; float m_D00C; float m_D00E; float m_D010; float m_D012; float m_D014; float m_D016; unsigned int r_D018[4]; };
struct blk_D01C_t { unsigned int m_D01C; unsigned int r_D01D[1]; float m_D01E; float m_D020; float m_D022; float m_D024; float m_D026; float m_D028; float m_D02A; float m_D02C; float m_D02E; float m_D030; float m_D032; unsigned int r_D034[4]; };
struct blk_D040_t { unsigned int m_D040; unsigned int r_D041[1]; float m_D042; float m_D044; float m_D046; float m_D048; float m_D04A; float m_D04C; float m_D04E; float m_D050; float m_D052; float m_D054; float m_D056; float m_D058; float m_D05A; float m_D05C; unsigned int m_D05E; unsigned int m_D05F; unsigned int m_D060; unsigned int m_D061; };
struct blk_D080_t { float m_D080; float m_D082; float m_D084; float m_D086; float m_D088; float m_D08A; float m_D08C; float m_D08E; float m_D090; float m_D092; float m_D094; float m_D096; float m_D098; float m_D09A; float m_D09C; float m_D09E; float m_D0A0; float m_D0A2; float m_D0A4; float m_D0A6; float m_D0A8; float m_D0AA; };
struct blk_D0C0_t { float m_D0C0; float m_D0C2; float m_D0C4; float m_D0C6; float m_D0C8; float m_D0CA; unsigned int m_D0CC; unsigned int m_D0CD; float m_D0CE; unsigned int r_D0D0[14]; float m_D0DE; float m_D0E0; unsigned int r_D0E2[10]; float m_D0EC; float m_D0EE; float m_D0F0; float m_D0F2; unsigned int r_D0F4[10]; float m_D0FE; };
struct blk_D100_t { float m_D100; float m_D102; float m_D104; unsigned int r_D106[2]; float m_D108; unsigned int r_D10A[6]; float m_D110; float m_D112; float m_D114; float m_D116; float m_D118; float m_D11A; float m_D11C; float m_D11E; float m_D120; unsigned int m_D122; unsigned int m_D123; float m_D124; unsigned int r_D126[14]; float m_D134; };
struct blk_D142_t { float m_D142; float m_D144; float m_D146; };
struct blk_D154_t { float m_D154; float m_D156; float m_D158; };
struct blk_D166_t { float m_D166; float m_D168; float m_D16A; };
struct blk_D1C0_t { float m_D1C0; float m_D1C2; };
struct blk_D1C9_t { unsigned int m_D1C9; unsigned int r_D1CA[1]; unsigned int m_D1CB; };
struct blk_D1CE_t { unsigned int m_D1CE; unsigned int r_D1CF[3]; float m_D1D2; float m_D1D4; float m_D1D6; float m_D1D8; unsigned int r_D1DA[4]; float m_D1DE; float m_D1E0; unsigned int r_D1E2[2]; float m_D1E4; unsigned int r_D1E6[2]; float m_D1E8; unsigned int r_D1EA[2]; float m_D1EC; unsigned int m_D1EE; unsigned int m_D1EF; };
struct blk_D200_t { float m_D200; float m_D202; float m_D204; float m_D206; float m_D208; float m_D20A; unsigned int r_D20C[4]; float m_D210; float m_D212; unsigned int r_D214[2]; float m_D216; unsigned int r_D218[2]; float m_D21A; unsigned int r_D21C[2]; float m_D21E; unsigned int m_D220; unsigned int m_D221; };
struct blk_D240_t { unsigned int m_D240; unsigned int r_D241[3]; float m_D244; float m_D246; float m_D248; float m_D24A; float m_D24C; float m_D24E; float m_D250; float m_D252; unsigned int r_D254[16]; float m_D264; float m_D266; float m_D268; float m_D26A; float m_D26C; float m_D26E; float m_D270; float m_D272; float m_D274; float m_D276; unsigned int r_D278[2]; float m_D27A; float m_D27C; float m_D27E; float m_D280; float m_D282; unsigned int r_D284[2]; float m_D286; unsigned int r_D288[2]; float m_D28A; float m_D28C; float m_D28E; float m_D290; float m_D292; float m_D294; float m_D296; float m_D298; float m_D29A; float m_D29C; float m_D29E; float m_D2A0; unsigned int r_D2A2[2]; float m_D2A4; float m_D2A6; float m_D2A8; float m_D2AA; float m_D2AC; float m_D2AE; float m_D2B0; float m_D2B2; unsigned int r_D2B4[2]; float m_D2B6; float m_D2B8; float m_D2BA; float m_D2BC; float m_D2BE; float m_D2C0; float m_D2C2; float m_D2C4; unsigned int r_D2C6[2]; float m_D2C8; float m_D2CA; float m_D2CC; float m_D2CE; float m_D2D0; float m_D2D2; float m_D2D4; float m_D2D6; unsigned int r_D2D8[2]; float m_D2DA; float m_D2DC; int m_D2DE; int m_D2DF; unsigned int m_D2E0; unsigned int m_D2E1; unsigned int m_D2E2; unsigned int r_D2E3[1]; float m_D2E4; float m_D2E6; float m_D2E8; };
struct blk_D340_t { unsigned int r_D340[2]; unsigned int m_D342; unsigned int r_D343[1]; int m_D344; int m_D345; int m_D346; int m_D347; unsigned int r_D348[1]; unsigned int m_D349; unsigned int m_D34A; unsigned int m_D34B; unsigned int m_D34C; union bits16_u m_D34D; union bits16_u m_D34E; union bits16_u m_D34F; unsigned int m_D350; unsigned int m_D351; unsigned int m_D352; unsigned int m_D353; unsigned int r_D354[1]; unsigned int m_D355; int m_D356; unsigned int m_D357; unsigned int m_D358; unsigned int m_D359; unsigned int r_D35A[2]; float m_D35C; float m_D35E; float m_D360; float m_D362; float m_D364; float m_D366; float m_D368; float m_D36A; };
struct blk_D44E_t { unsigned int m_D44E; unsigned int m_D44F; unsigned int r_D450[14]; unsigned int m_D45E; };
struct blk_D641_t { unsigned int m_D641; unsigned int m_D642; unsigned int m_D643; unsigned int m_D644; unsigned int m_D645; unsigned int m_D646; unsigned int m_D647; unsigned int m_D648; unsigned int m_D649; unsigned int m_D64A; unsigned int m_D64B; unsigned int m_D64C; unsigned int m_D64D; unsigned int m_D64E; unsigned int m_D64F; unsigned int m_D650; unsigned int m_D651; unsigned int m_D652; unsigned int m_D653; unsigned int m_D654; unsigned int m_D655; unsigned int m_D656; unsigned int m_D657; unsigned int m_D658; unsigned int m_D659; unsigned int m_D65A; unsigned int m_D65B; unsigned int m_D65C; unsigned int m_D65D; unsigned int m_D65E; unsigned int m_D65F; unsigned int m_D660; unsigned int m_D661; unsigned int m_D662; unsigned int m_D663; unsigned int m_D664; unsigned int m_D665; unsigned int m_D666; unsigned int m_D667; unsigned int m_D668; unsigned int m_D669; unsigned int m_D66A; unsigned int m_D66B; unsigned int m_D66C; unsigned int m_D66D; unsigned int m_D66E; unsigned int m_D66F; unsigned int m_D670; unsigned int m_D671; unsigned int m_D672; unsigned int m_D673; unsigned int r_D674[1]; unsigned int m_D675; unsigned int m_D676; unsigned int m_D677; unsigned int r_D678[1]; unsigned int m_D679; unsigned int m_D67A; unsigned int m_D67B; unsigned int m_D67C; };
struct blk_D680_t { unsigned int m_D680; unsigned int m_D681; unsigned int m_D682; unsigned int m_D683; unsigned int m_D684; int m_D685; int m_D686; int m_D687; int m_D688; int m_D689; int m_D68A; int m_D68B; int m_D68C; unsigned int m_D68D; unsigned int m_D68E; unsigned int r_D68F[1]; unsigned int m_D690; unsigned int m_D691; unsigned int m_D692; unsigned int m_D693; unsigned int m_D694; unsigned int m_D695; unsigned int m_D696; unsigned int m_D697; unsigned int m_D698; unsigned int m_D699; unsigned int m_D69A; };
struct blk_D6C0_t { float m_D6C0; float m_D6C2; float m_D6C4; float m_D6C6; float m_D6C8; float m_D6CA; float m_D6CC; float m_D6CE; float m_D6D0; float m_D6D2; float m_D6D4; float m_D6D6; float m_D6D8; float m_D6DA; float m_D6DC; float m_D6DE; float m_D6E0; float m_D6E2; float m_D6E4; float m_D6E6; float m_D6E8; float m_D6EA; float m_D6EC; float m_D6EE; float m_D6F0; float m_D6F2; float m_D6F4; float m_D6F6; float m_D6F8; float m_D6FA; float m_D6FC; float m_D6FE; };
struct blk_D704_t { unsigned int m_D704; unsigned int m_D705; unsigned int m_D706; unsigned int m_D707; unsigned int m_D708; unsigned int m_D709; unsigned int m_D70A; unsigned int m_D70B; unsigned int m_D70C; unsigned int m_D70D; unsigned int m_D70E; unsigned int m_D70F; unsigned int m_D710; unsigned int m_D711; unsigned int m_D712; unsigned int m_D713; unsigned int r_D714[1]; unsigned int m_D715; unsigned int m_D716; unsigned int r_D717[1]; unsigned int m_D718; unsigned int m_D719; unsigned int m_D71A; unsigned int r_D71B[3]; unsigned int m_D71E; unsigned int m_D71F; unsigned int m_D720; unsigned int m_D721; unsigned int m_D722; unsigned int m_D723; unsigned int m_D724; unsigned int m_D725; unsigned int r_D726[1]; unsigned int m_D727; unsigned int m_D728; unsigned int m_D729; unsigned int m_D72A; unsigned int m_D72B; unsigned int m_D72C; unsigned int m_D72D; unsigned int m_D72E; unsigned int r_D72F[1]; };
struct blk_D980_t { unsigned int m_D980; unsigned int m_D981; unsigned long m_D982; unsigned int r_D984[4]; unsigned int m_D988; unsigned int r_D989[1]; float m_D98A; unsigned int m_D98C; unsigned int m_D98D; unsigned long m_D98E; unsigned int r_D990[2]; unsigned int m_D992; unsigned int m_D993; unsigned int r_D994[6]; unsigned long m_D99A; unsigned long m_D99C; unsigned int r_D99E[6]; unsigned int m_D9A4; unsigned int m_D9A5; unsigned int m_D9A6; unsigned int r_D9A7[1]; unsigned long m_D9A8; unsigned long m_D9AA; float m_D9AC; unsigned long m_D9AE; unsigned int r_D9B0[2]; float m_D9B2; unsigned int m_D9B4; unsigned int r_D9B5[13]; union bits16_u m_D9C2; union bits16_u m_D9C3; unsigned int r_D9C4[2]; };
extern struct blk_C028_t ram_C028;
extern struct blk_C02C_t ram_C02C;
extern struct blk_C040_t ram_C040;
extern struct blk_C04E_t ram_C04E;
extern struct blk_C080_t ram_C080;
extern struct blk_C0C0_t ram_C0C0;
extern struct blk_C100_t ram_C100;
extern struct blk_C140_t ram_C140;
extern struct blk_C192_t ram_C192;
extern struct blk_C19C_t ram_C19C;
extern struct blk_C1C0_t ram_C1C0;
extern struct blk_C208_t ram_C208;
extern struct blk_C212_t ram_C212;
extern struct blk_C218_t ram_C218;
extern struct blk_C240_t ram_C240;
extern struct blk_C280_t ram_C280;
extern struct blk_C286_t ram_C286;
extern struct blk_C2C0_t ram_C2C0;
extern struct blk_C304_t ram_C304;
extern struct blk_C342_t ram_C342;
extern struct blk_C740_t ram_C740;
extern struct blk_C75A_t ram_C75A;
extern struct blk_CB50_t ram_CB50;
extern struct blk_CB80_t ram_CB80;
extern struct blk_CB9C_t ram_CB9C;
extern struct blk_CE6A_t ram_CE6A;
extern struct blk_CE70_t ram_CE70;
extern struct blk_CE80_t ram_CE80;
extern struct blk_CE8C_t ram_CE8C;
extern struct blk_CF92_t ram_CF92;
extern struct blk_CF9A_t ram_CF9A;
extern struct blk_CFFC_t ram_CFFC;
extern struct blk_D000_t ram_D000;
extern struct blk_D01C_t ram_D01C;
extern struct blk_D040_t ram_D040;
extern struct blk_D080_t ram_D080;
extern struct blk_D0C0_t ram_D0C0;
extern struct blk_D100_t ram_D100;
extern struct blk_D142_t ram_D142;
extern struct blk_D154_t ram_D154;
extern struct blk_D166_t ram_D166;
extern struct blk_D1C0_t ram_D1C0;
extern struct blk_D1C9_t ram_D1C9;
extern struct blk_D1CE_t ram_D1CE;
extern struct blk_D200_t ram_D200;
extern struct blk_D240_t ram_D240;
extern struct blk_D340_t ram_D340;
extern struct blk_D44E_t ram_D44E;
extern struct blk_D641_t ram_D641;
extern struct blk_D680_t ram_D680;
extern struct blk_D6C0_t ram_D6C0;
extern struct blk_D704_t ram_D704;
extern struct blk_D980_t ram_D980;
extern unsigned int var_C000;
extern unsigned int var_C001;
extern unsigned int var_C002;
extern unsigned int var_C003;
extern int var_C004;
extern int var_C005;
extern unsigned int var_C009;
extern unsigned int var_C00A;
extern int var_C00B;
extern unsigned int var_C00C;
extern int var_C00D;
extern unsigned int var_C00E;
extern unsigned int var_C00F;
extern unsigned int var_C010;
extern unsigned int var_C011;
extern unsigned int var_C012;
extern unsigned int var_C013;
extern unsigned int var_C014;
extern unsigned int var_C015;
extern unsigned int var_C016;
extern unsigned int var_C017;
extern unsigned int var_C018;
extern unsigned int var_C019;
extern unsigned int var_C01A;
extern unsigned int var_C01B;
extern unsigned int var_C01C;
extern unsigned long var_C01E;
extern unsigned long var_C020;
extern unsigned long var_C022;
extern unsigned long var_C024;
extern unsigned long var_C026;
extern float var_C180;
extern float var_C186;
extern unsigned long var_C18C;
extern unsigned int var_C19A;
extern float var_C204;
extern float var_C206;
extern float var_C20E;
extern float var_C210;
extern float var_C216;
extern unsigned int var_C23C;
extern float var_C300;
extern float var_C302;
extern float var_C352[];
extern unsigned int var_C73A;
extern float var_C750;
extern unsigned int var_C754;
extern float var_C768[];
extern unsigned int var_CB82;
extern unsigned int var_CC00[45];
extern unsigned int var_CC40[45];
extern unsigned int var_CDAC;
extern unsigned int var_CDAD;
extern unsigned int var_CDAE;
extern unsigned int var_CDAF;
extern unsigned int var_CDB0;
extern unsigned int var_CDB1;
extern unsigned int var_CDB2;
extern unsigned int var_CDB3;
extern unsigned int var_CDB4;
extern unsigned int var_CDB5;
extern unsigned int var_CDB6;
extern unsigned int var_CDB7;
extern unsigned int var_CDB8;
extern unsigned int var_CDB9;
extern unsigned int var_CDBA;
extern unsigned int var_CDBB;
extern unsigned int var_CDBC;
extern unsigned int var_CDBD;
extern unsigned int var_CDC0;
extern unsigned int var_CDC1;
extern unsigned int var_CDC2;
extern unsigned int var_CDC3;
extern unsigned int var_CDC4;
extern unsigned int var_CDC5;
extern unsigned int var_CDC6;
extern unsigned int var_CDC7;
extern unsigned int var_CDC8;
extern unsigned int var_CDC9;
extern unsigned int var_CDCA;
extern unsigned int var_CDCB;
extern unsigned int var_CDCC;
extern unsigned int var_CDCD;
extern unsigned int var_CDCE;
extern unsigned int var_CDD0;
extern unsigned int var_CDD1;
extern unsigned int var_CDD2;
extern unsigned int var_CDD3;
extern unsigned int var_CDD4;
extern unsigned int var_CDD5;
extern unsigned int var_CDD6;
extern unsigned int var_CDD7;
extern unsigned int var_CDD8;
extern unsigned int var_CDD9;
extern unsigned int var_CDDA;
extern unsigned int var_CDDB;
extern unsigned int var_CDDC;
extern unsigned int var_CDDD;
extern unsigned int var_CDDE;
extern unsigned int var_CDDF;
extern unsigned int var_CDE0;
extern unsigned int var_CDE1;
extern unsigned int var_CDE2;
extern unsigned int var_CDE3;
extern unsigned int var_CDE4;
extern unsigned int var_CDE5;
extern unsigned int var_CDE6;
extern unsigned int var_CDE7;
extern unsigned int var_CDE8;
extern unsigned int var_CDE9;
extern unsigned int var_CDEA;
extern unsigned int var_CDEB;
extern unsigned int var_CDEC;
extern unsigned int var_CDED;
extern unsigned int var_CDEE;
extern unsigned int var_CDEF;
extern unsigned int var_CDF0;
extern unsigned int var_CDF1;
extern unsigned int var_CDF2;
extern unsigned int var_CDF3;
extern unsigned int var_CDF4;
extern unsigned int var_CDF5;
extern unsigned int var_CDF6;
extern unsigned int var_CDF7;
extern unsigned int var_CDF8;
extern unsigned int var_CDF9;
extern unsigned int var_CDFA;
extern unsigned int var_CDFB;
extern unsigned int var_CDFC;
extern unsigned int var_CDFD;
extern unsigned int var_CDFE;
extern unsigned int var_CDFF;
extern unsigned int var_CE00;
extern unsigned int var_CE01;
extern unsigned int var_CE02;
extern float var_CE04;
extern float var_CE06;
extern float var_CE08;
extern float var_CE0A;
extern float var_CE0C;
extern float var_CE0E;
extern float var_CE10;
extern float var_CE12;
extern float var_CE14;
extern float var_CE16;
extern float var_CE18;
extern float var_CE1A;
extern float var_CE1C;
extern float var_CE1E;
extern float var_CE20;
extern float var_CE22;
extern float var_CE24;
extern float var_CE26;
extern float var_CE28;
extern float var_CE2A;
extern float var_CE2C;
extern float var_CE2E;
extern float var_CE30;
extern float var_CE32;
extern float var_CE34;
extern float var_CE36;
extern unsigned long var_CE38;
extern float var_CE3A;
extern float var_CE3C;
extern float var_CE3E;
extern float var_CE40;
extern float var_CE42;
extern float var_CE44;
extern float var_CE46;
extern float var_CE48;
extern float var_CE4A;
extern float var_CE4C;
extern float var_CE4E;
extern float var_CE50;
extern float var_CE52;
extern float var_CE54;
extern float var_CE56;
extern float var_CE58;
extern float var_CE5A;
extern float var_CE5C;
extern float var_CE5E;
extern float var_CE60;
extern float var_CE62;
extern float var_CE64;
extern float var_CE66;
extern float var_CE68;
extern unsigned int var_CEC0[];
extern unsigned int var_CF88;
extern unsigned int var_CF89;
extern unsigned int var_CF8A;
extern unsigned int var_CF8B;
extern unsigned int var_CF8C;
extern unsigned int var_CF8D;
extern unsigned int var_CF8E;
extern union bits16_u var_CF8F;
extern unsigned int var_CF90;
extern unsigned int var_CF91;
extern unsigned int var_CFC0;
extern unsigned int var_CFC1;
extern unsigned int var_CFC2;
extern unsigned int var_CFC3;
extern unsigned int var_CFC4;
extern unsigned int var_CFC5;
extern unsigned int var_CFC6;
extern unsigned int var_CFC8;
extern unsigned int var_CFC9;
extern unsigned int var_CFCA;
extern unsigned int var_CFCB;
extern unsigned int var_CFCC;
extern unsigned int var_CFCD;
extern unsigned int var_CFCE;
extern unsigned int var_CFCF;
extern unsigned int var_CFD0;
extern unsigned int var_CFD1;
extern unsigned int var_CFD2;
extern unsigned int var_CFD3;
extern unsigned int var_CFD4;
extern unsigned int var_CFD5;
extern unsigned int var_CFD6;
extern unsigned int var_CFD7;
extern unsigned int var_CFD8;
extern unsigned int var_CFD9;
extern unsigned int var_CFDA;
extern unsigned int var_CFDB;
extern unsigned int var_CFDC;
extern float var_CFDE;
extern float var_CFE0;
extern float var_CFE2;
extern float var_CFE4;
extern float var_CFE6;
extern float var_CFE8;
extern float var_CFEA;
extern float var_CFEC;
extern float var_CFF0;
extern float var_CFF2;
extern float var_CFF4;
extern float var_CFF6;
extern float var_CFF8;
extern float var_CFFA;
extern float var_D0AC;
extern float var_D0AE;
extern float var_D0B0;
extern float var_D0B2;
extern float var_D136;
extern float var_D148;
extern float var_D15A;
extern float var_D15E;
extern unsigned int var_D180;
extern unsigned int var_D181;
extern unsigned int var_D182;
extern unsigned int var_D183;
extern unsigned int var_D184;
extern unsigned int var_D185;
extern unsigned int var_D186;
extern int var_D187;
extern int var_D188;
extern unsigned int var_D189;
extern unsigned int var_D18A;
extern unsigned int var_D18B;
extern unsigned int var_D18C;
extern unsigned int var_D18D;
extern unsigned int var_D18E;
extern unsigned int var_D18F;
extern unsigned int var_D190;
extern unsigned int var_D191;
extern unsigned int var_D192;
extern unsigned int var_D193;
extern unsigned int var_D194;
extern unsigned int var_D195;
extern unsigned int var_D196;
extern unsigned int var_D197;
extern unsigned int var_D198;
extern unsigned int var_D199;
extern unsigned int var_D19A;
extern unsigned int var_D19B;
extern float var_D19C;
extern float var_D19E;
extern float var_D1A0;
extern unsigned long var_D1A2;
extern float var_D1A4;
extern unsigned long var_D1A6;
extern float var_D1A8;
extern float var_D1AA;
extern unsigned long var_D1AC;
extern unsigned long var_D1AE;
extern float var_D1B0;
extern unsigned long var_D1B2[];
extern float var_D1C4;
extern float var_D1C6;
extern unsigned int var_D1C8;
extern unsigned int var_D2EE;
extern unsigned int var_D300;
extern unsigned int var_D301;
extern unsigned int var_D302;
extern unsigned int var_D303;
extern unsigned int var_D304;
extern unsigned int var_D305;
extern unsigned int var_D306;
extern union bits16_u var_D307;
extern unsigned int var_D308;
extern unsigned int var_D309;
extern unsigned int var_D30A;
extern unsigned int var_D30B;
extern unsigned int var_D30C;
extern unsigned int var_D30D;
extern unsigned int var_D30E;
extern unsigned int var_D30F;
extern unsigned int var_D310;
extern unsigned int var_D311;
extern unsigned int var_D312;
extern unsigned int var_D313;
extern unsigned int var_D314;
extern unsigned int var_D315;
extern unsigned int var_D316;
extern unsigned int var_D317;
extern unsigned int var_D318;
extern unsigned int var_D319;
extern unsigned int var_D31A;
extern float var_D31C;
extern float var_D31E;
extern float var_D320;
extern float var_D322;
extern float var_D324;
extern float var_D326;
extern float var_D328;
extern float var_D32A;
extern float var_D32C;
extern float var_D32E;
extern float var_D330;
extern float var_D332;
extern float var_D334;
extern float var_D336;
extern unsigned int var_D382[];
extern unsigned int var_D44A;
extern unsigned int var_D44B;
extern unsigned int var_D44C;
extern unsigned int var_D44D;
extern unsigned int var_D45F;
extern union bits16_u var_D600;
extern union bits16_u var_D601;
extern union bits16_u var_D602;
extern unsigned int var_D69B;
extern unsigned int var_D69C;
extern unsigned int var_D69D;
extern float var_D700;
extern float var_D702;
extern unsigned int var_D731;
extern unsigned int var_D742;
extern union bits16_u var_D743;
extern unsigned int var_D744;
extern unsigned int var_D745;
extern unsigned int var_D747;
extern unsigned int var_D748;
extern unsigned int var_D749;
extern unsigned int var_D74A;
extern unsigned int var_D74B;
extern unsigned int var_D74C;
extern unsigned int var_D74D;
extern unsigned int var_D74E;
extern unsigned int var_D74F;
extern unsigned int var_D750;
extern unsigned int var_D751;
extern unsigned int var_D752;
extern union bits16_u var_D753;
extern unsigned int var_D754;
extern unsigned int var_D755;
extern unsigned int var_D756;
extern unsigned int var_D757;
extern unsigned int var_D758;
extern unsigned int var_D759;
extern unsigned int var_D75A;
extern unsigned int var_D75B;
extern unsigned int var_D75C;
extern unsigned int var_D75E;
extern unsigned int var_D75F;
extern unsigned int var_D760;
extern unsigned int var_D780[100];
extern unsigned int var_D900;
extern unsigned int var_D901;
extern unsigned int var_D902;
extern unsigned int var_D903;
extern unsigned int var_D904;
extern unsigned int var_D905;
extern unsigned int var_D906;
extern unsigned int var_D907;
extern unsigned int var_D908;
extern unsigned int var_D909;
extern unsigned int var_D90A;
extern unsigned int var_D90B;
extern unsigned int var_D90C;
extern unsigned int var_D90D;
extern union bits32_u var_D90E;
extern unsigned int var_D910[10];
extern unsigned int var_D940[45];
#define var_C028 ram_C028.m_C028
#define var_C02A ram_C028.m_C02A
#define var_C02C ram_C02C.m_C02C
#define var_C030 ram_C02C.m_C030
#define var_C031 ram_C02C.m_C031
#define var_C032 ram_C02C.m_C032
#define var_C040 ram_C040.m_C040
#define var_C042 ram_C040.m_C042
#define var_C044 ram_C040.m_C044
#define var_C046 ram_C040.m_C046
#define var_C048 ram_C040.m_C048
#define var_C04A ram_C040.m_C04A
#define var_C04C ram_C040.m_C04C
#define var_C04E ram_C04E.m_C04E
#define var_C050 ram_C04E.m_C050
#define var_C052 ram_C04E.m_C052
#define var_C054 ram_C04E.m_C054
#define var_C056 ram_C04E.m_C056
#define var_C058 ram_C04E.m_C058
#define var_C05A ram_C04E.m_C05A
#define var_C05C ram_C04E.m_C05C
#define var_C05E ram_C04E.m_C05E
#define var_C060 ram_C04E.m_C060
#define var_C062 ram_C04E.m_C062
#define var_C063 ram_C04E.m_C063
#define var_C080 ram_C080.m_C080
#define var_C086 ram_C080.m_C086
#define var_C08C ram_C080.m_C08C
#define var_C092 ram_C080.m_C092
#define var_C098 ram_C080.m_C098
#define var_C0C0 ram_C0C0.m_C0C0
#define var_C0C2 ram_C0C0.m_C0C2
#define var_C0C4 ram_C0C0.m_C0C4
#define var_C0C6 ram_C0C0.m_C0C6
#define var_C0C8 ram_C0C0.m_C0C8
#define var_C0CA ram_C0C0.m_C0CA
#define var_C0CC ram_C0C0.m_C0CC
#define var_C0CE ram_C0C0.m_C0CE
#define var_C0D0 ram_C0C0.m_C0D0
#define var_C0D2 ram_C0C0.m_C0D2
#define var_C0D4 ram_C0C0.m_C0D4
#define var_C0D8 ram_C0C0.m_C0D8
#define var_C0DA ram_C0C0.m_C0DA
#define var_C0DC ram_C0C0.m_C0DC
#define var_C0E0 ram_C0C0.m_C0E0
#define var_C0E6 ram_C0C0.m_C0E6
#define var_C0E8 ram_C0C0.m_C0E8
#define var_C0EA ram_C0C0.m_C0EA
#define var_C100 ram_C100.m_C100
#define var_C102 ram_C100.m_C102
#define var_C104 ram_C100.m_C104
#define var_C110 ram_C100.m_C110
#define var_C112 ram_C100.m_C112
#define var_C114 ram_C100.m_C114
#define var_C118 ram_C100.m_C118
#define var_C119 ram_C100.m_C119
#define var_C11C ram_C100.m_C11C
#define var_C11E ram_C100.m_C11E
#define var_C120 ram_C100.m_C120
#define var_C122 ram_C100.m_C122
#define var_C124 ram_C100.m_C124
#define var_C126 ram_C100.m_C126
#define var_C128 ram_C100.m_C128
#define var_C12A ram_C100.m_C12A
#define var_C12C ram_C100.m_C12C
#define var_C12E ram_C100.m_C12E
#define var_C140 ram_C140.m_C140
#define var_C142 ram_C140.m_C142
#define var_C144 ram_C140.m_C144
#define var_C146 ram_C140.m_C146
#define var_C148 ram_C140.m_C148
#define var_C14A ram_C140.m_C14A
#define var_C14C ram_C140.m_C14C
#define var_C14E ram_C140.m_C14E
#define var_C150 ram_C140.m_C150
#define var_C152 ram_C140.m_C152
#define var_C154 ram_C140.m_C154
#define var_C156 ram_C140.m_C156
#define var_C158 ram_C140.m_C158
#define var_C15A ram_C140.m_C15A
#define var_C15C ram_C140.m_C15C
#define var_C15E ram_C140.m_C15E
#define var_C160 ram_C140.m_C160
#define var_C162 ram_C140.m_C162
#define var_C164 ram_C140.m_C164
#define var_C166 ram_C140.m_C166
#define var_C168 ram_C140.m_C168
#define var_C16A ram_C140.m_C16A
#define var_C16C ram_C140.m_C16C
#define var_C16E ram_C140.m_C16E
#define var_C170 ram_C140.m_C170
#define var_C172 ram_C140.m_C172
#define var_C174 ram_C140.m_C174
#define var_C192 ram_C192.m_C192
#define var_C194 ram_C192.m_C194
#define var_C196 ram_C192.m_C196
#define var_C198 ram_C192.m_C198
#define var_C19C ram_C19C.m_C19C
#define var_C1A2 ram_C19C.m_C1A2
#define var_C1A8 ram_C19C.m_C1A8
#define var_C1B4 ram_C19C.m_C1B4
#define var_C1C0 ram_C1C0.m_C1C0
#define var_C1C3 ram_C1C0.m_C1C3
#define var_C1C6 ram_C1C0.m_C1C6
#define var_C1C9 ram_C1C0.m_C1C9
#define var_C1CC ram_C1C0.m_C1CC
#define var_C1CF ram_C1C0.m_C1CF
#define var_C1D2 ram_C1C0.m_C1D2
#define var_C1D5 ram_C1C0.m_C1D5
#define var_C1D8 ram_C1C0.m_C1D8
#define var_C1DB ram_C1C0.m_C1DB
#define var_C1DE ram_C1C0.m_C1DE
#define var_C1E4 ram_C1C0.m_C1E4
#define var_C1E7 ram_C1C0.m_C1E7
#define var_C1EA ram_C1C0.m_C1EA
#define var_C1ED ram_C1C0.m_C1ED
#define var_C1F0 ram_C1C0.m_C1F0
#define var_C1F3 ram_C1C0.m_C1F3
#define var_C1F6 ram_C1C0.m_C1F6
#define var_C208 ram_C208.m_C208
#define var_C20A ram_C208.m_C20A
#define var_C212 ram_C212.m_C212
#define var_C214 ram_C212.m_C214
#define var_C218 ram_C218.m_C218
#define var_C21A ram_C218.m_C21A
#define var_C21C ram_C218.m_C21C
#define var_C220 ram_C218.m_C220
#define var_C222 ram_C218.m_C222
#define var_C224 ram_C218.m_C224
#define var_C226 ram_C218.m_C226
#define var_C228 ram_C218.m_C228
#define var_C22A ram_C218.m_C22A
#define var_C22C ram_C218.m_C22C
#define var_C22E ram_C218.m_C22E
#define var_C232 ram_C218.m_C232
#define var_C234 ram_C218.m_C234
#define var_C236 ram_C218.m_C236
#define var_C238 ram_C218.m_C238
#define var_C23A ram_C218.m_C23A
#define var_C240 ram_C240.m_C240
#define var_C242 ram_C240.m_C242
#define var_C244 ram_C240.m_C244
#define var_C246 ram_C240.m_C246
#define var_C248 ram_C240.m_C248
#define var_C24A ram_C240.m_C24A
#define var_C24C ram_C240.m_C24C
#define var_C24E ram_C240.m_C24E
#define var_C250 ram_C240.m_C250
#define var_C252 ram_C240.m_C252
#define var_C254 ram_C240.m_C254
#define var_C256 ram_C240.m_C256
#define var_C258 ram_C240.m_C258
#define var_C25A ram_C240.m_C25A
#define var_C25C ram_C240.m_C25C
#define var_C25E ram_C240.m_C25E
#define var_C25F ram_C240.m_C25F
#define var_C260 ram_C240.m_C260
#define var_C261 ram_C240.m_C261
#define var_C262 ram_C240.m_C262
#define var_C264 ram_C240.m_C264
#define var_C266 ram_C240.m_C266
#define var_C269 ram_C240.m_C269
#define var_C26C ram_C240.m_C26C
#define var_C26E ram_C240.m_C26E
#define var_C272 ram_C240.m_C272
#define var_C274 ram_C240.m_C274
#define var_C276 ram_C240.m_C276
#define var_C278 ram_C240.m_C278
#define var_C27A ram_C240.m_C27A
#define var_C27C ram_C240.m_C27C
#define var_C27E ram_C240.m_C27E
#define var_C280 ram_C280.m_C280
#define var_C284 ram_C280.m_C284
#define var_C286 ram_C286.m_C286
#define var_C288 ram_C286.m_C288
#define var_C28A ram_C286.m_C28A
#define var_C28C ram_C286.m_C28C
#define var_C28E ram_C286.m_C28E
#define var_C290 ram_C286.m_C290
#define var_C292 ram_C286.m_C292
#define var_C296 ram_C286.m_C296
#define var_C298 ram_C286.m_C298
#define var_C29A ram_C286.m_C29A
#define var_C29C ram_C286.m_C29C
#define var_C29E ram_C286.m_C29E
#define var_C2A0 ram_C286.m_C2A0
#define var_C2A2 ram_C286.m_C2A2
#define var_C2A4 ram_C286.m_C2A4
#define var_C2A8 ram_C286.m_C2A8
#define var_C2AA ram_C286.m_C2AA
#define var_C2AC ram_C286.m_C2AC
#define var_C2AE ram_C286.m_C2AE
#define var_C2B0 ram_C286.m_C2B0
#define var_C2B2 ram_C286.m_C2B2
#define var_C2B4 ram_C286.m_C2B4
#define var_C2B6 ram_C286.m_C2B6
#define var_C2BA ram_C286.m_C2BA
#define var_C2BC ram_C286.m_C2BC
#define var_C2BE ram_C286.m_C2BE
#define var_C2C0 ram_C2C0.m_C2C0
#define var_C2C2 ram_C2C0.m_C2C2
#define var_C2C4 ram_C2C0.m_C2C4
#define var_C2C6 ram_C2C0.m_C2C6
#define var_C2C8 ram_C2C0.m_C2C8
#define var_C2CC ram_C2C0.m_C2CC
#define var_C2CE ram_C2C0.m_C2CE
#define var_C2D0 ram_C2C0.m_C2D0
#define var_C2D2 ram_C2C0.m_C2D2
#define var_C2D4 ram_C2C0.m_C2D4
#define var_C2D6 ram_C2C0.m_C2D6
#define var_C2D8 ram_C2C0.m_C2D8
#define var_C2DA ram_C2C0.m_C2DA
#define var_C2DE ram_C2C0.m_C2DE
#define var_C2E0 ram_C2C0.m_C2E0
#define var_C2E2 ram_C2C0.m_C2E2
#define var_C2E4 ram_C2C0.m_C2E4
#define var_C2E6 ram_C2C0.m_C2E6
#define var_C304 ram_C304.m_C304
#define var_C306 ram_C304.m_C306
#define var_C308 ram_C304.m_C308
#define var_C30A ram_C304.m_C30A
#define var_C30C ram_C304.m_C30C
#define var_C30E ram_C304.m_C30E
#define var_C310 ram_C304.m_C310
#define var_C312 ram_C304.m_C312
#define var_C314 ram_C304.m_C314
#define var_C316 ram_C304.m_C316
#define var_C318 ram_C304.m_C318
#define var_C31A ram_C304.m_C31A
#define var_C31C ram_C304.m_C31C
#define var_C31D ram_C304.m_C31D
#define var_C31E ram_C304.m_C31E
#define var_C31F ram_C304.m_C31F
#define var_C320 ram_C304.m_C320
#define var_C322 ram_C304.m_C322
#define var_C324 ram_C304.m_C324
#define var_C326 ram_C304.m_C326
#define var_C328 ram_C304.m_C328
#define var_C32A ram_C304.m_C32A
#define var_C32C ram_C304.m_C32C
#define var_C32E ram_C304.m_C32E
#define var_C330 ram_C304.m_C330
#define var_C332 ram_C304.m_C332
#define var_C334 ram_C304.m_C334
#define var_C336 ram_C304.m_C336
#define var_C338 ram_C304.m_C338
#define var_C33C ram_C304.m_C33C
#define var_C33E ram_C304.m_C33E
#define var_C342 ram_C342.m_C342
#define var_C344 ram_C342.m_C344
#define var_C346 ram_C342.m_C346
#define var_C348 ram_C342.m_C348
#define var_C34A ram_C342.m_C34A
#define var_C34C ram_C342.m_C34C
#define var_C34E ram_C342.m_C34E
#define var_C350 ram_C342.m_C350
#define var_C740 ram_C740.m_C740
#define var_C742 ram_C740.m_C742
#define var_C744 ram_C740.m_C744
#define var_C746 ram_C740.m_C746
#define var_C748 ram_C740.m_C748
#define var_C74A ram_C740.m_C74A
#define var_C74C ram_C740.m_C74C
#define var_C74E ram_C740.m_C74E
#define var_C74F ram_C740.m_C74F
#define var_C75A ram_C75A.m_C75A
#define var_C75C ram_C75A.m_C75C
#define var_C75E ram_C75A.m_C75E
#define var_C760 ram_C75A.m_C760
#define var_C762 ram_C75A.m_C762
#define var_CB50 ram_CB50.m_CB50
#define var_CB52 ram_CB50.m_CB52
#define var_CB54 ram_CB50.m_CB54
#define var_CB56 ram_CB50.m_CB56
#define var_CB58 ram_CB50.m_CB58
#define var_CB5A ram_CB50.m_CB5A
#define var_CB5C ram_CB50.m_CB5C
#define var_CB5E ram_CB50.m_CB5E
#define var_CB60 ram_CB50.m_CB60
#define var_CB64 ram_CB50.m_CB64
#define var_CB66 ram_CB50.m_CB66
#define var_CB68 ram_CB50.m_CB68
#define var_CB6A ram_CB50.m_CB6A
#define var_CB6C ram_CB50.m_CB6C
#define var_CB6E ram_CB50.m_CB6E
#define var_CB70 ram_CB50.m_CB70
#define var_CB72 ram_CB50.m_CB72
#define var_CB74 ram_CB50.m_CB74
#define var_CB76 ram_CB50.m_CB76
#define var_CB78 ram_CB50.m_CB78
#define var_CB7A ram_CB50.m_CB7A
#define var_CB7C ram_CB50.m_CB7C
#define var_CB7E ram_CB50.m_CB7E
#define var_CB80 ram_CB80.m_CB80
#define var_CB81 ram_CB80.m_CB81
#define var_CB9C ram_CB9C.m_CB9C
#define var_CBA0 ram_CB9C.m_CBA0
#define var_CBA4 ram_CB9C.m_CBA4
#define var_CBA8 ram_CB9C.m_CBA8
#define var_CBAC ram_CB9C.m_CBAC
#define var_CE6A ram_CE6A.m_CE6A
#define var_CE6C ram_CE6A.m_CE6C
#define var_CE6E ram_CE6A.m_CE6E
#define var_CE70 ram_CE70.m_CE70
#define var_CE72 ram_CE70.m_CE72
#define var_CE74 ram_CE70.m_CE74
#define var_CE75 ram_CE70.m_CE75
#define var_CE76 ram_CE70.m_CE76
#define var_CE80 ram_CE80.m_CE80
#define var_CE81 ram_CE80.m_CE81
#define var_CE82 ram_CE80.m_CE82
#define var_CE83 ram_CE80.m_CE83
#define var_CE84 ram_CE80.m_CE84
#define var_CE85 ram_CE80.m_CE85
#define var_CE86 ram_CE80.m_CE86
#define var_CE87 ram_CE80.m_CE87
#define var_CE88 ram_CE80.m_CE88
#define var_CE89 ram_CE80.m_CE89
#define var_CE8A ram_CE80.m_CE8A
#define var_CE8B ram_CE80.m_CE8B
#define var_CE8C ram_CE8C.m_CE8C
#define var_CE8D ram_CE8C.m_CE8D
#define var_CE92 ram_CE8C.m_CE92
#define var_CE93 ram_CE8C.m_CE93
#define var_CE94 ram_CE8C.m_CE94
#define var_CE96 ram_CE8C.m_CE96
#define var_CE97 ram_CE8C.m_CE97
#define var_CE9C ram_CE8C.m_CE9C
#define var_CE9D ram_CE8C.m_CE9D
#define var_CE9E ram_CE8C.m_CE9E
#define var_CEA0 ram_CE8C.m_CEA0
#define var_CEA2 ram_CE8C.m_CEA2
#define var_CF92 ram_CF92.m_CF92
#define var_CF93 ram_CF92.m_CF93
#define var_CF94 ram_CF92.m_CF94
#define var_CF95 ram_CF92.m_CF95
#define var_CF96 ram_CF92.m_CF96
#define var_CF97 ram_CF92.m_CF97
#define var_CF98 ram_CF92.m_CF98
#define var_CF99 ram_CF92.m_CF99
#define var_CF9A ram_CF9A.m_CF9A
#define var_CF9B ram_CF9A.m_CF9B
#define var_CF9C ram_CF9A.m_CF9C
#define var_CF9E ram_CF9A.m_CF9E
#define var_CFA0 ram_CF9A.m_CFA0
#define var_CFA2 ram_CF9A.m_CFA2
#define var_CFA4 ram_CF9A.m_CFA4
#define var_CFA6 ram_CF9A.m_CFA6
#define var_CFA8 ram_CF9A.m_CFA8
#define var_CFAC ram_CF9A.m_CFAC
#define var_CFAE ram_CF9A.m_CFAE
#define var_CFB0 ram_CF9A.m_CFB0
#define var_CFB2 ram_CF9A.m_CFB2
#define var_CFFC ram_CFFC.m_CFFC
#define var_CFFE ram_CFFC.m_CFFE
#define var_D000 ram_D000.m_D000
#define var_D004 ram_D000.m_D004
#define var_D006 ram_D000.m_D006
#define var_D008 ram_D000.m_D008
#define var_D00A ram_D000.m_D00A
#define var_D00C ram_D000.m_D00C
#define var_D00E ram_D000.m_D00E
#define var_D010 ram_D000.m_D010
#define var_D012 ram_D000.m_D012
#define var_D014 ram_D000.m_D014
#define var_D016 ram_D000.m_D016
#define var_D01C ram_D01C.m_D01C
#define var_D01E ram_D01C.m_D01E
#define var_D020 ram_D01C.m_D020
#define var_D022 ram_D01C.m_D022
#define var_D024 ram_D01C.m_D024
#define var_D026 ram_D01C.m_D026
#define var_D028 ram_D01C.m_D028
#define var_D02A ram_D01C.m_D02A
#define var_D02C ram_D01C.m_D02C
#define var_D02E ram_D01C.m_D02E
#define var_D030 ram_D01C.m_D030
#define var_D032 ram_D01C.m_D032
#define var_D040 ram_D040.m_D040
#define var_D042 ram_D040.m_D042
#define var_D044 ram_D040.m_D044
#define var_D046 ram_D040.m_D046
#define var_D048 ram_D040.m_D048
#define var_D04A ram_D040.m_D04A
#define var_D04C ram_D040.m_D04C
#define var_D04E ram_D040.m_D04E
#define var_D050 ram_D040.m_D050
#define var_D052 ram_D040.m_D052
#define var_D054 ram_D040.m_D054
#define var_D056 ram_D040.m_D056
#define var_D058 ram_D040.m_D058
#define var_D05A ram_D040.m_D05A
#define var_D05C ram_D040.m_D05C
#define var_D05E ram_D040.m_D05E
#define var_D05F ram_D040.m_D05F
#define var_D060 ram_D040.m_D060
#define var_D061 ram_D040.m_D061
#define var_D080 ram_D080.m_D080
#define var_D082 ram_D080.m_D082
#define var_D084 ram_D080.m_D084
#define var_D086 ram_D080.m_D086
#define var_D088 ram_D080.m_D088
#define var_D08A ram_D080.m_D08A
#define var_D08C ram_D080.m_D08C
#define var_D08E ram_D080.m_D08E
#define var_D090 ram_D080.m_D090
#define var_D092 ram_D080.m_D092
#define var_D094 ram_D080.m_D094
#define var_D096 ram_D080.m_D096
#define var_D098 ram_D080.m_D098
#define var_D09A ram_D080.m_D09A
#define var_D09C ram_D080.m_D09C
#define var_D09E ram_D080.m_D09E
#define var_D0A0 ram_D080.m_D0A0
#define var_D0A2 ram_D080.m_D0A2
#define var_D0A4 ram_D080.m_D0A4
#define var_D0A6 ram_D080.m_D0A6
#define var_D0A8 ram_D080.m_D0A8
#define var_D0AA ram_D080.m_D0AA
#define var_D0C0 ram_D0C0.m_D0C0
#define var_D0C2 ram_D0C0.m_D0C2
#define var_D0C4 ram_D0C0.m_D0C4
#define var_D0C6 ram_D0C0.m_D0C6
#define var_D0C8 ram_D0C0.m_D0C8
#define var_D0CA ram_D0C0.m_D0CA
#define var_D0CC ram_D0C0.m_D0CC
#define var_D0CD ram_D0C0.m_D0CD
#define var_D0CE ram_D0C0.m_D0CE
#define var_D0DE ram_D0C0.m_D0DE
#define var_D0E0 ram_D0C0.m_D0E0
#define var_D0EC ram_D0C0.m_D0EC
#define var_D0EE ram_D0C0.m_D0EE
#define var_D0F0 ram_D0C0.m_D0F0
#define var_D0F2 ram_D0C0.m_D0F2
#define var_D0FE ram_D0C0.m_D0FE
#define var_D100 ram_D100.m_D100
#define var_D102 ram_D100.m_D102
#define var_D104 ram_D100.m_D104
#define var_D108 ram_D100.m_D108
#define var_D110 ram_D100.m_D110
#define var_D112 ram_D100.m_D112
#define var_D114 ram_D100.m_D114
#define var_D116 ram_D100.m_D116
#define var_D118 ram_D100.m_D118
#define var_D11A ram_D100.m_D11A
#define var_D11C ram_D100.m_D11C
#define var_D11E ram_D100.m_D11E
#define var_D120 ram_D100.m_D120
#define var_D122 ram_D100.m_D122
#define var_D123 ram_D100.m_D123
#define var_D124 ram_D100.m_D124
#define var_D134 ram_D100.m_D134
#define var_D142 ram_D142.m_D142
#define var_D144 ram_D142.m_D144
#define var_D146 ram_D142.m_D146
#define var_D154 ram_D154.m_D154
#define var_D156 ram_D154.m_D156
#define var_D158 ram_D154.m_D158
#define var_D166 ram_D166.m_D166
#define var_D168 ram_D166.m_D168
#define var_D16A ram_D166.m_D16A
#define var_D1C0 ram_D1C0.m_D1C0
#define var_D1C2 ram_D1C0.m_D1C2
#define var_D1C9 ram_D1C9.m_D1C9
#define var_D1CB ram_D1C9.m_D1CB
#define var_D1CE ram_D1CE.m_D1CE
#define var_D1D2 ram_D1CE.m_D1D2
#define var_D1D4 ram_D1CE.m_D1D4
#define var_D1D6 ram_D1CE.m_D1D6
#define var_D1D8 ram_D1CE.m_D1D8
#define var_D1DE ram_D1CE.m_D1DE
#define var_D1E0 ram_D1CE.m_D1E0
#define var_D1E4 ram_D1CE.m_D1E4
#define var_D1E8 ram_D1CE.m_D1E8
#define var_D1EC ram_D1CE.m_D1EC
#define var_D1EE ram_D1CE.m_D1EE
#define var_D1EF ram_D1CE.m_D1EF
#define var_D200 ram_D200.m_D200
#define var_D202 ram_D200.m_D202
#define var_D204 ram_D200.m_D204
#define var_D206 ram_D200.m_D206
#define var_D208 ram_D200.m_D208
#define var_D20A ram_D200.m_D20A
#define var_D210 ram_D200.m_D210
#define var_D212 ram_D200.m_D212
#define var_D216 ram_D200.m_D216
#define var_D21A ram_D200.m_D21A
#define var_D21E ram_D200.m_D21E
#define var_D220 ram_D200.m_D220
#define var_D221 ram_D200.m_D221
#define var_D240 ram_D240.m_D240
#define var_D244 ram_D240.m_D244
#define var_D246 ram_D240.m_D246
#define var_D248 ram_D240.m_D248
#define var_D24A ram_D240.m_D24A
#define var_D24C ram_D240.m_D24C
#define var_D24E ram_D240.m_D24E
#define var_D250 ram_D240.m_D250
#define var_D252 ram_D240.m_D252
#define var_D264 ram_D240.m_D264
#define var_D266 ram_D240.m_D266
#define var_D268 ram_D240.m_D268
#define var_D26A ram_D240.m_D26A
#define var_D26C ram_D240.m_D26C
#define var_D26E ram_D240.m_D26E
#define var_D270 ram_D240.m_D270
#define var_D272 ram_D240.m_D272
#define var_D274 ram_D240.m_D274
#define var_D276 ram_D240.m_D276
#define var_D27A ram_D240.m_D27A
#define var_D27C ram_D240.m_D27C
#define var_D27E ram_D240.m_D27E
#define var_D280 ram_D240.m_D280
#define var_D282 ram_D240.m_D282
#define var_D286 ram_D240.m_D286
#define var_D28A ram_D240.m_D28A
#define var_D28C ram_D240.m_D28C
#define var_D28E ram_D240.m_D28E
#define var_D290 ram_D240.m_D290
#define var_D292 ram_D240.m_D292
#define var_D294 ram_D240.m_D294
#define var_D296 ram_D240.m_D296
#define var_D298 ram_D240.m_D298
#define var_D29A ram_D240.m_D29A
#define var_D29C ram_D240.m_D29C
#define var_D29E ram_D240.m_D29E
#define var_D2A0 ram_D240.m_D2A0
#define var_D2A4 ram_D240.m_D2A4
#define var_D2A6 ram_D240.m_D2A6
#define var_D2A8 ram_D240.m_D2A8
#define var_D2AA ram_D240.m_D2AA
#define var_D2AC ram_D240.m_D2AC
#define var_D2AE ram_D240.m_D2AE
#define var_D2B0 ram_D240.m_D2B0
#define var_D2B2 ram_D240.m_D2B2
#define var_D2B6 ram_D240.m_D2B6
#define var_D2B8 ram_D240.m_D2B8
#define var_D2BA ram_D240.m_D2BA
#define var_D2BC ram_D240.m_D2BC
#define var_D2BE ram_D240.m_D2BE
#define var_D2C0 ram_D240.m_D2C0
#define var_D2C2 ram_D240.m_D2C2
#define var_D2C4 ram_D240.m_D2C4
#define var_D2C8 ram_D240.m_D2C8
#define var_D2CA ram_D240.m_D2CA
#define var_D2CC ram_D240.m_D2CC
#define var_D2CE ram_D240.m_D2CE
#define var_D2D0 ram_D240.m_D2D0
#define var_D2D2 ram_D240.m_D2D2
#define var_D2D4 ram_D240.m_D2D4
#define var_D2D6 ram_D240.m_D2D6
#define var_D2DA ram_D240.m_D2DA
#define var_D2DC ram_D240.m_D2DC
#define var_D2DE ram_D240.m_D2DE
#define var_D2DF ram_D240.m_D2DF
#define var_D2E0 ram_D240.m_D2E0
#define var_D2E1 ram_D240.m_D2E1
#define var_D2E2 ram_D240.m_D2E2
#define var_D2E4 ram_D240.m_D2E4
#define var_D2E6 ram_D240.m_D2E6
#define var_D2E8 ram_D240.m_D2E8
#define var_D342 ram_D340.m_D342
#define var_D344 ram_D340.m_D344
#define var_D345 ram_D340.m_D345
#define var_D346 ram_D340.m_D346
#define var_D347 ram_D340.m_D347
#define var_D349 ram_D340.m_D349
#define var_D34A ram_D340.m_D34A
#define var_D34B ram_D340.m_D34B
#define var_D34C ram_D340.m_D34C
#define var_D34D ram_D340.m_D34D
#define var_D34E ram_D340.m_D34E
#define var_D34F ram_D340.m_D34F
#define var_D350 ram_D340.m_D350
#define var_D351 ram_D340.m_D351
#define var_D352 ram_D340.m_D352
#define var_D353 ram_D340.m_D353
#define var_D355 ram_D340.m_D355
#define var_D356 ram_D340.m_D356
#define var_D357 ram_D340.m_D357
#define var_D358 ram_D340.m_D358
#define var_D359 ram_D340.m_D359
#define var_D35C ram_D340.m_D35C
#define var_D35E ram_D340.m_D35E
#define var_D360 ram_D340.m_D360
#define var_D362 ram_D340.m_D362
#define var_D364 ram_D340.m_D364
#define var_D366 ram_D340.m_D366
#define var_D368 ram_D340.m_D368
#define var_D36A ram_D340.m_D36A
#define var_D44E ram_D44E.m_D44E
#define var_D44F ram_D44E.m_D44F
#define var_D45E ram_D44E.m_D45E
#define var_D641 ram_D641.m_D641
#define var_D642 ram_D641.m_D642
#define var_D643 ram_D641.m_D643
#define var_D644 ram_D641.m_D644
#define var_D645 ram_D641.m_D645
#define var_D646 ram_D641.m_D646
#define var_D647 ram_D641.m_D647
#define var_D648 ram_D641.m_D648
#define var_D649 ram_D641.m_D649
#define var_D64A ram_D641.m_D64A
#define var_D64B ram_D641.m_D64B
#define var_D64C ram_D641.m_D64C
#define var_D64D ram_D641.m_D64D
#define var_D64E ram_D641.m_D64E
#define var_D64F ram_D641.m_D64F
#define var_D650 ram_D641.m_D650
#define var_D651 ram_D641.m_D651
#define var_D652 ram_D641.m_D652
#define var_D653 ram_D641.m_D653
#define var_D654 ram_D641.m_D654
#define var_D655 ram_D641.m_D655
#define var_D656 ram_D641.m_D656
#define var_D657 ram_D641.m_D657
#define var_D658 ram_D641.m_D658
#define var_D659 ram_D641.m_D659
#define var_D65A ram_D641.m_D65A
#define var_D65B ram_D641.m_D65B
#define var_D65C ram_D641.m_D65C
#define var_D65D ram_D641.m_D65D
#define var_D65E ram_D641.m_D65E
#define var_D65F ram_D641.m_D65F
#define var_D660 ram_D641.m_D660
#define var_D661 ram_D641.m_D661
#define var_D662 ram_D641.m_D662
#define var_D663 ram_D641.m_D663
#define var_D664 ram_D641.m_D664
#define var_D665 ram_D641.m_D665
#define var_D666 ram_D641.m_D666
#define var_D667 ram_D641.m_D667
#define var_D668 ram_D641.m_D668
#define var_D669 ram_D641.m_D669
#define var_D66A ram_D641.m_D66A
#define var_D66B ram_D641.m_D66B
#define var_D66C ram_D641.m_D66C
#define var_D66D ram_D641.m_D66D
#define var_D66E ram_D641.m_D66E
#define var_D66F ram_D641.m_D66F
#define var_D670 ram_D641.m_D670
#define var_D671 ram_D641.m_D671
#define var_D672 ram_D641.m_D672
#define var_D673 ram_D641.m_D673
#define var_D675 ram_D641.m_D675
#define var_D676 ram_D641.m_D676
#define var_D677 ram_D641.m_D677
#define var_D679 ram_D641.m_D679
#define var_D67A ram_D641.m_D67A
#define var_D67B ram_D641.m_D67B
#define var_D67C ram_D641.m_D67C
#define var_D680 ram_D680.m_D680
#define var_D681 ram_D680.m_D681
#define var_D682 ram_D680.m_D682
#define var_D683 ram_D680.m_D683
#define var_D684 ram_D680.m_D684
#define var_D685 ram_D680.m_D685
#define var_D686 ram_D680.m_D686
#define var_D687 ram_D680.m_D687
#define var_D688 ram_D680.m_D688
#define var_D689 ram_D680.m_D689
#define var_D68A ram_D680.m_D68A
#define var_D68B ram_D680.m_D68B
#define var_D68C ram_D680.m_D68C
#define var_D68D ram_D680.m_D68D
#define var_D68E ram_D680.m_D68E
#define var_D690 ram_D680.m_D690
#define var_D691 ram_D680.m_D691
#define var_D692 ram_D680.m_D692
#define var_D693 ram_D680.m_D693
#define var_D694 ram_D680.m_D694
#define var_D695 ram_D680.m_D695
#define var_D696 ram_D680.m_D696
#define var_D697 ram_D680.m_D697
#define var_D698 ram_D680.m_D698
#define var_D699 ram_D680.m_D699
#define var_D69A ram_D680.m_D69A
#define var_D6C0 ram_D6C0.m_D6C0
#define var_D6C2 ram_D6C0.m_D6C2
#define var_D6C4 ram_D6C0.m_D6C4
#define var_D6C6 ram_D6C0.m_D6C6
#define var_D6C8 ram_D6C0.m_D6C8
#define var_D6CA ram_D6C0.m_D6CA
#define var_D6CC ram_D6C0.m_D6CC
#define var_D6CE ram_D6C0.m_D6CE
#define var_D6D0 ram_D6C0.m_D6D0
#define var_D6D2 ram_D6C0.m_D6D2
#define var_D6D4 ram_D6C0.m_D6D4
#define var_D6D6 ram_D6C0.m_D6D6
#define var_D6D8 ram_D6C0.m_D6D8
#define var_D6DA ram_D6C0.m_D6DA
#define var_D6DC ram_D6C0.m_D6DC
#define var_D6DE ram_D6C0.m_D6DE
#define var_D6E0 ram_D6C0.m_D6E0
#define var_D6E2 ram_D6C0.m_D6E2
#define var_D6E4 ram_D6C0.m_D6E4
#define var_D6E6 ram_D6C0.m_D6E6
#define var_D6E8 ram_D6C0.m_D6E8
#define var_D6EA ram_D6C0.m_D6EA
#define var_D6EC ram_D6C0.m_D6EC
#define var_D6EE ram_D6C0.m_D6EE
#define var_D6F0 ram_D6C0.m_D6F0
#define var_D6F2 ram_D6C0.m_D6F2
#define var_D6F4 ram_D6C0.m_D6F4
#define var_D6F6 ram_D6C0.m_D6F6
#define var_D6F8 ram_D6C0.m_D6F8
#define var_D6FA ram_D6C0.m_D6FA
#define var_D6FC ram_D6C0.m_D6FC
#define var_D6FE ram_D6C0.m_D6FE
#define var_D704 ram_D704.m_D704
#define var_D705 ram_D704.m_D705
#define var_D706 ram_D704.m_D706
#define var_D707 ram_D704.m_D707
#define var_D708 ram_D704.m_D708
#define var_D709 ram_D704.m_D709
#define var_D70A ram_D704.m_D70A
#define var_D70B ram_D704.m_D70B
#define var_D70C ram_D704.m_D70C
#define var_D70D ram_D704.m_D70D
#define var_D70E ram_D704.m_D70E
#define var_D70F ram_D704.m_D70F
#define var_D710 ram_D704.m_D710
#define var_D711 ram_D704.m_D711
#define var_D712 ram_D704.m_D712
#define var_D713 ram_D704.m_D713
#define var_D715 ram_D704.m_D715
#define var_D716 ram_D704.m_D716
#define var_D718 ram_D704.m_D718
#define var_D719 ram_D704.m_D719
#define var_D71A ram_D704.m_D71A
#define var_D71E ram_D704.m_D71E
#define var_D71F ram_D704.m_D71F
#define var_D720 ram_D704.m_D720
#define var_D721 ram_D704.m_D721
#define var_D722 ram_D704.m_D722
#define var_D723 ram_D704.m_D723
#define var_D724 ram_D704.m_D724
#define var_D725 ram_D704.m_D725
#define var_D727 ram_D704.m_D727
#define var_D728 ram_D704.m_D728
#define var_D729 ram_D704.m_D729
#define var_D72A ram_D704.m_D72A
#define var_D72B ram_D704.m_D72B
#define var_D72C ram_D704.m_D72C
#define var_D72D ram_D704.m_D72D
#define var_D72E ram_D704.m_D72E
#define var_D980 ram_D980.m_D980
#define var_D981 ram_D980.m_D981
#define var_D982 ram_D980.m_D982
#define var_D988 ram_D980.m_D988
#define var_D98A ram_D980.m_D98A
#define var_D98C ram_D980.m_D98C
#define var_D98D ram_D980.m_D98D
#define var_D98E ram_D980.m_D98E
#define var_D992 ram_D980.m_D992
#define var_D993 ram_D980.m_D993
#define var_D99A ram_D980.m_D99A
#define var_D99C ram_D980.m_D99C
#define var_D9A4 ram_D980.m_D9A4
#define var_D9A5 ram_D980.m_D9A5
#define var_D9A6 ram_D980.m_D9A6
#define var_D9A8 ram_D980.m_D9A8
#define var_D9AA ram_D980.m_D9AA
#define var_D9AC ram_D980.m_D9AC
#define var_D9AE ram_D980.m_D9AE
#define var_D9B2 ram_D980.m_D9B2
#define var_D9B4 ram_D980.m_D9B4
#define var_D9C2 ram_D980.m_D9C2
#define var_D9C3 ram_D980.m_D9C3
#endif
