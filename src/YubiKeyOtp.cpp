/*
 * Copyright (C) 2026 Slava Monich <slava@monich.com>
 *
 * You may use this file under the terms of the BSD license as follows:
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer
 *     in the documentation and/or other materials provided with the
 *     distribution.
 *
 *  3. Neither the names of the copyright holders nor the names of its
 *     contributors may be used to endorse or promote products derived
 *     from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * HOLDERS OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * The views and conclusions contained in the software and documentation
 * are those of the authors and should not be interpreted as representing
 * any official policies, either expressed or implied.
 */

#include "YubiKeyOtp.h"

#include "HarbourDebug.h"

YubiKeyOtp::YubiKeyOtp() :
    iType(YubiKeyTokenType_Unknown),
    iAlg(YubiKeyAlgorithm_Unknown),
    iDigits(0),
    iMiniHash(0),
    iTotpPeriod(0),
    iRequireTouch(false)
{}

YubiKeyOtp::YubiKeyOtp(
    const YubiKeyOtp& aOtp) :
    iName(aOtp.iName),
    iType(aOtp.iType),
    iAlg(aOtp.iAlg),
    iDigits(aOtp.iDigits),
    iMiniHash(aOtp.iMiniHash),
    iTotpPeriod(aOtp.iTotpPeriod),
    iRequireTouch(aOtp.iRequireTouch)
{}

YubiKeyOtp::YubiKeyOtp(
    QByteArray aName) :
    iName(aName),
    iType(YubiKeyTokenType_Unknown),
    iAlg(YubiKeyAlgorithm_Unknown),
    iDigits(0),
    iMiniHash(0),
    iTotpPeriod(0),
    iRequireTouch(false)
{}

bool
YubiKeyOtp::equals(
    const YubiKeyOtp& aOtp) const
{
    return iMiniHash == aOtp.iMiniHash &&
        iTotpPeriod== aOtp.iTotpPeriod &&
        iRequireTouch== aOtp.iRequireTouch &&
        iDigits == aOtp.iDigits &&
        iType == aOtp.iType &&
        iAlg == aOtp.iAlg &&
        iName == aOtp.iName;
}

YubiKeyOtp&
YubiKeyOtp::operator = (
    const YubiKeyOtp& aOtp)
{
    iName = aOtp.iName;
    iType = aOtp.iType;
    iAlg = aOtp.iAlg;
    iDigits = aOtp.iDigits;
    iMiniHash = aOtp.iMiniHash;
    iTotpPeriod = aOtp.iTotpPeriod;
    iRequireTouch = aOtp.iRequireTouch;
    return *this;
}

bool
YubiKeyOtp::operator == (
    const YubiKeyOtp& aOtp) const
{
    return equals(aOtp);
}

bool
YubiKeyOtp::operator != (
    const YubiKeyOtp& aOtp) const
{
    return !equals(aOtp);
}

bool
YubiKeyOtp::isValid() const
{
    return iType != YubiKeyTokenType_Unknown &&
        iAlg != YubiKeyAlgorithm_Unknown &&
        !iName.isEmpty();
}

#if HARBOUR_DEBUG
QDebug
operator << (
    QDebug aDebug,
    const YubiKeyOtp& aOtp)
{
    if (aOtp.isValid()) {
        QDebugStateSaver saver(aDebug);
        aDebug.nospace() << "YubiKeyOtp(" << QString::fromUtf8(aOtp.iName) <<
            ", " << aOtp.iType << ", " << aOtp.iAlg << ", " << aOtp.iDigits <<
            ", " <<  aOtp.iMiniHash << ", " <<  aOtp.iTotpPeriod <<
            ", " << aOtp.iRequireTouch << ")";
    } else {
        aDebug << "YubiKeyOtp()";
    }
    return aDebug;
}
#endif // HARBOUR_DEBUG
