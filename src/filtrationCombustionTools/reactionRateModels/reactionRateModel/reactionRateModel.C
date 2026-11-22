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

#include "reactionRateModel.H"
#include "Time.H"
#include "fvMesh.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
    defineTypeNameAndDebug(reactionRateModel, 0);
    defineRunTimeSelectionTable(reactionRateModel, dictionary);
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::reactionRateModel::reactionRateModel
(
    const volScalarField& rho,
    const dictionary& rDict
)
:
    mesh_(rho.mesh()),
    rho0_
    (
        IOobject
        (
            rho.name() + "0",
            mesh_.time().constant(),
            mesh_,
            IOobject::READ_IF_PRESENT,
            IOobject::NO_WRITE
        ),
//        mesh_,
//        dimensionedScalar(rho.dimensions(), Zero)
		rho
    ),
    dict_(rDict.subDict("rateConstant"))
{
    // Check if rho0 was read from file
    if (!rho0_.headerOk())
    {
        // If not, initialize from current rho field
    //    rho0_ = rho;

        WarningInFunction
            << "Field " << rho.name() << "0 not found in constant directory. "
            << "Initializing from current density field at time "
            << mesh_.time().timeName() << endl;
    }
    else
    {
        Info<< "Read initial density field " << rho.name() << "0 from constant"
            << endl;
    }
}


// * * * * * * * * * * * * * * * * Selectors * * * * * * * * * * * * * * * * //

Foam::autoPtr<Foam::reactionRateModel>
Foam::reactionRateModel::New
(
    const volScalarField& rho,
    const dictionary& rDict
)
{
    // Get the model type from the rateConstant sub-dictionary
    const dictionary& rateDict = rDict.subDict("rateConstant");
    const word modelType(rateDict.get<word>("type"));

    Info<< "Selecting reaction rate model " << modelType << endl;

    auto* ctorPtr = dictionaryConstructorTable(modelType);

    if (!ctorPtr)
    {
        FatalIOErrorInLookup
        (
            rateDict,
            "reactionRateModel",
            modelType,
            *dictionaryConstructorTablePtr_
        ) << exit(FatalIOError);
    }

    return autoPtr<reactionRateModel>(ctorPtr(rho, rDict));
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

bool Foam::reactionRateModel::read(const dictionary& dict)
{
    return true;
}


// ************************************************************************* //
