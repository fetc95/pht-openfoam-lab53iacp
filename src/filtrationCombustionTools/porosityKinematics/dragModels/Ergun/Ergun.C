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

#include "Ergun.H"
#include "addToRunTimeSelectionTable.H"
#include "fvc.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace dragModels
{
    defineTypeNameAndDebug(Ergun, 0);
    addToRunTimeSelectionTable
    (
        dragModel,
        Ergun,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::dragModels::Ergun::Ergun
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    dragModel(dict, pK),
    d_
    (
        "d",
        dimLength,
        dict.get<scalar>("d")
    )
{
    Info<< "    Using Ergun drag model with particle diameter: "
        << d_.value() << " m" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::dragModels::Ergun::KD() const
{
    // KD = 150 * (1-φ)² / (d² * φ³)
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KD",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        150.0 * sqr(1.0 - Porosity_) / (sqr(d_) * pow3(Porosity_))
    );
}


Foam::tmp<Foam::volScalarField>
Foam::dragModels::Ergun::KD2() const
{
    // KD2 = 1.75 * (1-φ) / (d * φ³)
    return tmp<volScalarField>::New
    (
        IOobject
        (
            "KD2",
            mesh_.time().timeName(),
            mesh_,
            IOobject::NO_READ,
            IOobject::NO_WRITE,
            IOobject::NO_REGISTER
        ),
        1.75 * (1.0 - Porosity_) / (d_ * pow3(Porosity_))
    );
}


bool Foam::dragModels::Ergun::read
(
    const dictionary& dict
)
{
    dragModel::read(dict);
    
    d_ = dimensionedScalar
    (
        "d",
        dimLength,
        dict.get<scalar>("d")
    );
    
    return true;
}


// ************************************************************************* //
