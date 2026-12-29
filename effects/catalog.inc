constexpr float par23[]={0.38f,13.0f,3.0f};
constexpr uint32_t pal23[]={0x00000000u,0x112944ffu,0x105051ffu,0x008777ffu,0x01b989ffu,0x31e19fffu,0x85ffbeffu,0xbaffceffu,0xeaffcfffu,0xffffffffu,0x31e19f50u,0x0087778fu,0x00000000u};
constexpr float par45[]={0.78f,18.0f,9.0f};
constexpr uint32_t pal45[]={0x00000000u,0x124837ffu,0x116446ffu,0x118155ffu,0x47ab44ffu,0x7dd634ffu,0xafea55ffu,0xe1ff77ffu,0xf0ffbbffu,0xffffffffu,0x7dd63450u,0x1181558fu};
constexpr float par65[]={0.38f,18.0f,4.0f};
constexpr uint32_t pal65[]={0x00000000u,0x503247ffu,0x78474affu,0xa15c4dffu,0xd08b5affu,0xffbb68ffu,0xffd699ffu,0xfff1cbffu,0xfff8e5ffu,0xffffffffu,0xffbb6850u,0xa15c4d8fu};
constexpr float par72[]={0.38f,13.0f,3.0f};
constexpr uint32_t pal72[]={0x00000000u,0x192743ffu,0x30405effu,0x485979ffu,0x6d8aa9ffu,0x92bbd9ffu,0xb8ddecffu,0xdfffffffu,0xefffffffu,0xffffffffu,0x92bbd950u,0x4859798fu};
constexpr float par95[]={0.38f,13.0f,3.0f};
constexpr uint32_t pal95[]={0x00000000u,0x503247ffu,0x78474affu,0xa15c4dffu,0xd08b5affu,0xffbb68ffu,0xffd699ffu,0xfff1cbffu,0xfff8e5ffu,0xffffffffu,0xffbb6850u,0xa15c4d8fu};
constexpr float par121[]={0.53f,18.0f,16.0f};
constexpr uint32_t pal121[]={0x00000000u,0x331544ffu,0x511b71ffu,0x70219effu,0x9e38c5ffu,0xcc50edffu,0xe583f6ffu,0xffb6ffffu,0xffdaffffu,0xffffffffu,0xcc50ed50u,0x70219e8fu};
constexpr std::array<Recipe,6> all_recipes={{
{337,"龙爪",4,Family::atlas18fx,"claw","龙,element:dragon,shape:claw,category:physical","atlas18fx/fx.cpp","1.0","preset",par23,3,pal23,13,"life,radius,count"},
{202,"终极吸取",256,Family::atlas18fx,"flight","草,flight,element:grass,shape:burst,use:drain,category:special,stage:cast,stage:hit,stage:decay,algorithm_group:flight,family:atlas18fx","atlas18fx/fx.cpp","1.0","preset",par45,3,pal45,12,"life,radius,count"},
{387,"珍藏",2048,Family::atlas18fx,"flight","一般,flight,element:normal,shape:burst,use:attack,category:physical,stage:cast,stage:hit,stage:decay,algorithm_group:flight,family:atlas18fx","atlas18fx/fx.cpp","1.0","preset",par65,3,pal65,12,"life,radius,count"},
{232,"金属爪",32768,Family::atlas18fx,"air","钢,air,element:steel,shape:sweep,use:attack,category:physical,stage:cast,stage:hit,stage:decay,algorithm_group:air,family:atlas18fx","atlas18fx/fx.cpp","1.0","preset",par72,3,pal72,12,"life,radius,count"},
{10,"抓",2048,Family::atlas18fx,"air","一般,air,element:normal,shape:sweep,use:attack,category:physical,stage:cast,stage:hit,stage:decay,algorithm_group:air,family:atlas18fx","atlas18fx/fx.cpp","1.0","preset",par95,3,pal95,12,"life,radius,count"},
{92,"剧毒",4096,Family::atlas18fx,"venom","毒,venom,element:poison,shape:status,use:status,category:status,stage:apply,stage:decay,stage:sustain,algorithm_group:venom,family:atlas18fx","atlas18fx/fx.cpp","1.0","preset",par121,3,pal121,12,"life,radius,count"},
}};
