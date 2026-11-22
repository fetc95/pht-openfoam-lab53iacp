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
        \kappa_r = (1 - \phi) / (1 + 0.5\phi)
    \f]
    where \f$\phi\f$ is porosity.

SourceFiles
    MaxwellEucken.C

\*---------------------------------------------------------------------------*/

#ifndef MaxwellEuckenRelativeThermalConductivity_H
#define MaxwellEuckenRelativeThermalConductivity_H

#include "relativeThermalConductivityModel.H"

namespace Foam
{
namespace relativeThermalConductivityModels
{

class MaxwellEucken : public relativeThermalConductivityModel
{
public:
    TypeName("MaxwellEucken");
    MaxwellEucken(const dictionary&, const porosityKinematics&);
	virtual ~MaxwellEucken() = default;
    virtual tmp<volScalarField> relativeKappa() const override;
    virtual bool read(const dictionary&);
};

}
}
#endif
