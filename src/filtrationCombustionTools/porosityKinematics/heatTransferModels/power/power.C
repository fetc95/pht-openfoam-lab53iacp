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

#include "power.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace heatTransferModels
{
    defineTypeNameAndDebug(power, 0);
    addToRunTimeSelectionTable
    (
        heatTransferModel,
        power,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::heatTransferModels::power::power
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    heatTransferModel(dict, pK),
    b_(dict.get<scalar>("b")),
    KH0_
    (
        "KH0",
        dimEnergy/dimTime/dimVolume/dimTemperature,  // [W/(m^3 K)]
        dict.get<scalar>("KH0")
    ),
    Porosity0FieldName_("Porosity0"),
    Porosity0_
    (
        mesh_.lookupObject<volScalarField>(Porosity0FieldName_)
    )
{
    Info<< "    Using power-law heat transfer model:" << endl
        << "        exponent b = " << b_ << endl
        << "        reference KH0 = " << KH0_.value() << " W/(m^3 K)" << endl;
//        << "        initial porosity field: " << Porosity0FieldName_ << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::heatTransferModels::power::KH() const
{
    // Get reference to initial porosity field from porosityKinematics
//    const volScalarField& Porosity0 = pK_.Porosity0();
    
    // Avoid division by zero: if (1 - Porosity0) is zero or negative, use small value
    volScalarField denominator = max(1.0 - Porosity0_, dimensionedScalar("small", dimless, 1e-10));
    
    // KH = KH0 * ((1 - Porosity) / (1 - Porosity0))^b
    tmp<volScalarField> tKH = pow((1.0 - Porosity_)/denominator, b_);
    
    // Apply reference coefficient
    tKH.ref() *= KH0_;
    
    return tKH;
}


bool Foam::heatTransferModels::power::read
(
    const dictionary& dict
)
{
    heatTransferModel::read(dict);
    
    b_ = dict.get<scalar>("b");
    KH0_ = dimensionedScalar
    (
        "KH0",
        dimensionSet(1, -3, -3, 1, 0, 0, 0),
        dict.get<scalar>("KH0")
    );
//    Porosity0FieldName_ = dict.getOrDefault<word>("Porosity0Field", "Porosity0");
    
    return true;
}


// ************************************************************************* //
