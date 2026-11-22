/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2025 Author Name
    Copyright (C) 2025 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

Class
    Foam::relativeThermalConductivityModels::linear

Description
    Linear model for relative thermal conductivity:
    \f[
        \kappa_r = 1 - 1.5\phi + 0.5\phi^2
    \f]
    where \f$\phi\f$ is porosity.

SourceFiles
    MaxwellEucken.C

\*---------------------------------------------------------------------------*/

#ifndef CobleKingeryRelativeThermalConductivity_H
#define CobleKingeryRelativeThermalConductivity_H

#include "relativeThermalConductivityModel.H"

namespace Foam
{
namespace relativeThermalConductivityModels
{

class CobleKingery : public relativeThermalConductivityModel
{
public:
    TypeName("CobleKingery");
    CobleKingery(const dictionary&, const porosityKinematics&);
	virtual ~CobleKingery() = default;
    virtual tmp<volScalarField> relativeKappa() const override;
    virtual bool read(const dictionary&);
};

}
}
#endif
