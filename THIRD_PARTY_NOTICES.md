# Third-party notices

This file records third-party components used by SpaceSim. The project does not claim authorship of these components.

## SDL3

- **Component:** Simple DirectMedia Layer (SDL)
- **Upstream:** https://github.com/libsdl-org/SDL
- **Version:** 3.4.22
- **Release tag:** `release-3.4.22`
- **Pinned commit:** `4efb4a0d95e8187a77f2574d197e6843e483c5bf`
- **License:** zlib
- **Integration:** fetched from upstream source and built as a static library by CMake FetchContent; no prebuilt SDL binaries are committed.
- **Security review snapshot (2026-12-05):** the upstream GitHub Security page showed no published advisories. The repository did not have a dedicated security policy at the time of review; this is not proof that the library is vulnerability-free.

### License text

Copyright (C) 1997-2026 Sam Lantinga <slouken@libsdl.org> <slouken@libsdl.org>

This software is provided 'as-is', without any express or implied
warranty. In no event will the authors be held liable for any damages
arising from the use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

1. The origin of this software must not be misrepresented; you must not
   claim that you wrote the original software. If you use this software
   in a product, an acknowledgment in the product documentation would be
   appreciated but is not required.
2. Altered source versions must be plainly marked as such, and must not
   be misrepresented as being the original software.
3. This notice may not be removed or altered from any source distribution.

The upstream license is included in the SDL source distribution as
`LICENSE.txt`. Consult that file in the exact source revision used for a build.
