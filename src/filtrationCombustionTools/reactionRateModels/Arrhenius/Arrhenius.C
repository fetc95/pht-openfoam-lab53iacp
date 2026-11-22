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

#include "Arrhenius.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace reactionRateModels
{
    defineTypeNameAndDebug(Arrhenius, 0);
    addToRunTimeSelectionTable
    (
        reactionRateModel,
        Arrhenius,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::reactionRateModels::Arrhenius::Arrhenius
(
    const volScalarField& rho,
    const dictionary& rDict
)
:
    reactionRateModel(rho, rDict),
	A_("A",dimless/dimTime,0),
	Ta_("Ta",dimTemperature,0)
{
    const scalarList coeffs = dict().get<scalarList>("coeffs");
    if (coeffs.size() != 2)
    {
        FatalIOErrorInFunction(dict())
            << "Arrhenius model requires exactly 2 coefficients [A, Ta]"
            << exit(FatalIOError);
    }

    A_.value() = coeffs[0];

    Ta_.value() = coeffs[1];

    Info<< "    Using Arrhenius reaction rate:" << endl
        << "        A = " << A_.value() << " [1/s]" << endl
        << "        Ta = " << Ta_.value() << " [K]" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField>
Foam::reactionRateModels::Arrhenius::RRC
(
    const volScalarField& rho,
    const volScalarField& T
) const
{
	tmp<volScalarField> tRRC = A_ * exp(-Ta_ / T);
    return tRRC;
}


bool Foam::reactionRateModels::Arrhenius::read(const dictionary& dict)
{
    reactionRateModel::read(dict);
    const List<scalar> coeffs = dict.get<List<scalar>>("coeffs");
    if (coeffs.size() != 2)
    {
        return false;
    }
    A_ = dimensionedScalar("A", dimless/dimTime, coeffs[0]);
    Ta_ = dimensionedScalar("Ta", dimTemperature, coeffs[1]);
    return true;
}


// ************************************************************************* //
