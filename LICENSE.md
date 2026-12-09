# License

OREIntegration is free software: you can redistribute it and/or modify it under the terms of the
**GNU Lesser General Public License, version 3 or (at your option) any later version**
(SPDX-License-Identifier: `LGPL-3.0-or-later`).

Copyright (c) 2026 Christoff Gössl

OREIntegration is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the
implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public
License for more details.

The full license texts are part of this distribution:

- [COPYING.LESSER](COPYING.LESSER): GNU Lesser General Public License, version 3
- [COPYING](COPYING): GNU General Public License, version 3, which the LGPL version 3 refers to

If you did not receive them, see <https://www.gnu.org/licenses/>.

## Third-party code

The LGPL grant above covers only the code written for OREIntegration. The components below keep their own
licenses, and anyone redistributing OREIntegration, in source or binary form, must also meet their terms.

### EasyXLL

`src/Data/ExcelLink/EasyXLL.*`, `src/Data/ExcelLink/OperUtils.*` and `src/Data/ExcelLink/OperType.h` are derived from
EasyXLL, Copyright (C) 2002-2004 Eric NICOLAS, which is licensed under the GNU Lesser General Public License,
version 2 or (at your option) any later version. The original notice is kept in those files; the
modifications are distributed under the LGPL version 3 or later, as that clause permits.

### Open Source Risk Engine (ORE) and QuantLib

OREIntegration builds on and links against Open Source Risk Engine (ORE) and QuantLib, on which ORE is built.
Neither is part of this repository. Both are distributed under a modified BSD license with the same three
conditions, so the same requirements apply to both:

- A binary distribution of OREIntegration that includes ORE or QuantLib, whether linked statically or shipped as
  separate libraries, must reproduce their copyright notices, conditions and disclaimer in its documentation or
  other accompanying materials.
- The names of their copyright holders and contributors, including the Open Source Risk Group and the
  QuantLib Group, may not be used to endorse or promote OREIntegration without their written permission.

The ORE license is reproduced below. QuantLib's license, with its full list of copyright holders, is in the
`LICENSE.TXT` file of the QuantLib distribution and at <https://www.quantlib.org/license.shtml>; it must be
reproduced in the same way.

```text
Open Source Risk Engine (ORE) is

Copyright (C) 2016-2020 Quaternion Risk Management Ltd.
Copyright (C) 2021 Acadia Inc.
All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met :

    Redistributions of source code must retain the above copyright notice,
    this list of conditions and the following disclaimer.

    Redistributions in binary form must reproduce the above copyright notice,
    this list of conditions and the following disclaimer in the documentation
    and/or other materials provided with the distribution.

    Neither the names of the copyright holders nor the names of the Open Source
    Risk Group or its contributors may be used to endorse or promote products
    derived from this software without specific prior written permission.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR CONTRIBUTORS BE LIABLE
FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
```

### Boost

OREIntegration also links against Boost, which ORE and QuantLib depend on. Boost is not part of this repository.
It is distributed under the Boost Software License, version 1.0 (<https://www.boost.org/LICENSE_1_0.txt>), which
requires no notice in binary distributions; copies of Boost source code must keep the license text.

### Microsoft Excel XLL SDK

`src/Data/ExcelLink/XLCALL.H`, `src/Data/ExcelLink/win32/XLCALL32.LIB` and `src/Data/ExcelLink/x64/XLCALL32.LIB`
are taken from the Microsoft Excel 2013 XLL SDK (Microsoft Excel Developer's Toolkit, version 15.0).

- These files are Copyright (c) Microsoft Corporation, although the files themselves carry no notice.
- They are **not** covered by the GNU Lesser General Public License or any other license in this file. They are
  included only so that the project builds out of the box, and their use and redistribution are governed by the
  license terms of the Microsoft Excel XLL SDK.
- If you are not sure that those terms allow your intended use or redistribution, delete these files and
  replace them with the same files from your own copy of the Excel XLL SDK, available free of charge from Microsoft.
- `XLCALL32.LIB` only links OREIntegration to `XLCALL32.DLL`, which is part of Microsoft Excel. Excel itself is not
  distributed with OREIntegration and needs its own license from Microsoft.

Microsoft, Excel and Visual C++ are trademarks of the Microsoft group of companies. OREIntegration is not
affiliated with or endorsed by Microsoft.
