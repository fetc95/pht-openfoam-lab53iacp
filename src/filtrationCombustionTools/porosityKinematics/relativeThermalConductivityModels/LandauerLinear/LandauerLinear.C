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

\*---------------------------------------------------------------------------*/

#include "LandauerLinear.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{
namespace relativeThermalConductivityModels
{
    defineTypeNameAndDebug(LandauerLinear, 0);
    addToRunTimeSelectionTable(relativeThermalConductivityModel, LandauerLinear, dictionary);
}

Foam::relativeThermalConductivityModels::LandauerLinear::LandauerLinear(const dictionary& dict, const porosityKinematics& pK)
:
    relativeThermalConductivityModel(dict, pK)
{
    Info<< "    Using relative thermal conductivity model: positive part of 1 - 1.5 * Porosity" << endl;
}

Foam::tmp<Foam::volScalarField>
Foam::relativeThermalConductivityModels::LandauerLinear::relativeKappa() const
{
    const volScalarField kr = 1.0 - 1.5*Porosity_;
	
	return tmp<volScalarField>::New
    (
        IOobject
        (
            "relativeKappa",
            mesh_.time().timeName(),
            mesh_
        ),
        kr*pos0(kr)
    );
}

bool Foam::relativeThermalConductivityModels::LandauerLinear::read
(
    const dictionary& dict
)
{
    relativeThermalConductivityModel::read(dict);
    return true;
}
}
