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

#include "TichaPabst.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace relativeThermalConductivityModels
{
    defineTypeNameAndDebug(TichaPabst, 0);
    addToRunTimeSelectionTable
    (
        relativeThermalConductivityModel,
        TichaPabst,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::relativeThermalConductivityModels::TichaPabst::TichaPabst
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    relativeThermalConductivityModel(dict, pK),
    B_(dict.getOrDefault<scalar>("B", 1.5))
{
    Info<< "    Using Ticha-Pabst relative thermal conductivity model" << endl
        << "        B = " << B_ << " (spherical pores: 1.5)" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::relativeThermalConductivityModels::TichaPabst::relativeKappa() const
{
    // Avoid division by zero: if (1 - Porosity) is zero or very small
    volScalarField denominator = max(1.0 - Porosity_, dimensionedScalar("small", dimless, 1e-10));
    
    // Calculate argument: -B * Porosity / (1 - Porosity)
    volScalarField argument = -B_ * Porosity_ / denominator;
    
    // relativeKappa = exp(-B * Porosity / (1 - Porosity))
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "relativeKappa",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        exp(argument)
    );
}


bool Foam::relativeThermalConductivityModels::TichaPabst::read
(
    const dictionary& dict
)
{
    relativeThermalConductivityModel::read(dict);
    
    B_ = dict.getOrDefault<scalar>("B", 1.5);
    
    return true;
}


// ************************************************************************* //
