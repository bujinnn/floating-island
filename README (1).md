# Хөвдөг арал (C++ / OpenGL)

## Ажиллуулах (Visual Studio 2019/2022 ба түүнээс шинэ)
Нэмэлт сан суулгах шаардлагагүй. "Desktop development with C++" workload суусан байна.

1. Create a new project → **Empty Project** (C++) сонгоно.
2. `main.cpp`, `game.h`, `graphics.h` ба `world.h` файлыг төслийн хавтаст хуулна.
3. Solution Explorer → төсөл дээр баруун товч → Add → Existing Item → дөрвүүлэнг нь нэмнэ.
4. Properties → C/C++ → Language → C++ Language Standard: **ISO C++17**.
5. Properties → C/C++ → Command Line → Additional Options: `/utf-8`
6. Дээд талд **x64** сонгоод **Ctrl+F5**.

Өөр арга: бүх файлыг нэг хавтаст хийгээд File → Open → Folder (CMake автоматаар тохируулна).

## Удирдлага
WASD/сум: явах, Space: үсрэх, F: загасчлах, хулганы зүүн товч чирэх: камер эргүүлэх,
дугуй: ойртуулах, N: өдөр/шөнө, R: дахин эхлэх, Esc: гарах.

Даалгавар: 8 болор, 3 загас, 5 эрвээхэй, 3 бамбар (E), эцэст нь авдар нээх (E). Загас: цөөрмийн захад F дарж,
"ЧИМХЛЭЭ" гармагц дахин F дарна.

## Графикийн ойлголтууд (тайланд)
| Ойлголт | Кодод |
|---|---|
| 3D загварчлал | drawIsland, drawPlayer, drawCrystal, drawFish |
| Геометр хувиргалт | glTranslatef / glRotatef / glScalef, glPushMatrix (дүрийн гар, хөл) |
| Камер, проекц | gluLookAt, gluPerspective, gluOrtho2D (HUD) |
| Гэрэлтүүлэг | GL_LIGHT0 (чиглэлт), GL_LIGHT1 (цэгэн), emission |
| Текстур | makeTexture (процедурын), mipmap |
| Тунгалаг байдал | drawWater, alpha blending |
| Animation | долгион, загас, болор, мод, үүл, алхалт |

Тайлбар: хичээлд ойлгомжтой байлгах үүднээс OpenGL-ийн fixed-function pipeline ашиглав.
