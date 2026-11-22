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

#include "autocatalysis.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace reactionRateModels
{
    defineTypeNameAndDebug(autocatalysis, 0);
    addToRunTimeSelectionTable
    (
        reactionRateModel,
        autocatalysis,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::reactionRateModels::autocatalysis::autocatalysis
(
    const volScalarField& rho,
    const dictionary& rDict
)
:
    reactionRateModel(rho, rDict),
	A1_("A1",dimless/dimTime,0),
	Ta1_("Ta1_",dimTemperature,0),
	A2_("A2",dimless/dimTime,0),
	Ta2_("Ta2",dimTemperature,0)
{
    const scalarList coeffs = dict().get<scalarList>("coeffs");
    if (coeffs.size() != 4)
    {
        FatalIOErrorInFunction(dict())
            << "Autocatalysis model requires exactly 4 coefficients [A1, Ta1, A2, Ta2]"
            << exit(FatalIOError);
    }

    A1_.value() = coeffs[0];
    Ta1_.value() = coeffs[1];
    A2_.value() = coeffs[2];
    Ta2_.value() = coeffs[3];

    Info<< "    Using autocatalysis reaction rate:" << endl
        << "        A1 = " << A1_.value() << " [1/s]" << endl
        << "        Ta1 = " << Ta1_.value() << " [K]" << endl
        << "        A2 = " << A2_.value() << " [1/s]" << endl
        << "        Ta2 = " << Ta2_.value() << " [K]" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::reactionRateModels::autocatalysis::RRC
(
    const volScalarField& rho,
    const volScalarField& T
) const
{
    // Compute base term: A1*exp(-Ta1/T)
    tmp<volScalarField> tTerm1 = A1_ * exp(-Ta1_ / T);

    // Compute autocatalytic term: A2*exp(-Ta2/T) * (1 - rho/rho0)
    // Note: need to handle division by zero if rho0 is zero
    volScalarField rhoRatio = rho / max(rho0_, dimensionedScalar("small", rho0_.dimensions(), SMALL));
    tmp<volScalarField> tTerm2 = A2_ * exp(-Ta2_ / T) * (1.0 - rhoRatio);

    return tTerm1 + tTerm2;
}


bool Foam::reactionRateModels::autocatalysis::read(const dictionary& dict)
{
    reactionRateModel::read(dict);
    const List<scalar> coeffs = dict.get<List<scalar>>("coeffs");
    if (coeffs.size() != 4)
    {
        return false;
    }
    A1_ = dimensionedScalar("A1", dimless/dimTime, coeffs[0]);
    Ta1_ = dimensionedScalar("Ta1", dimTemperature, coeffs[1]);
    A2_ = dimensionedScalar("A2", dimless/dimTime, coeffs[2]);
    Ta2_ = dimensionedScalar("Ta2", dimTemperature, coeffs[3]);
    return true;
}


// ************************************************************************* //
