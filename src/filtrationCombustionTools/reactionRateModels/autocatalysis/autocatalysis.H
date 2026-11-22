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
    Foam::reactionRateModels::autocatalysis

Description
    Autocatalysis reaction rate model.

    Parameters:
    - coeffs: four values [A1, Ta1, A2, Ta2]
        A1 : pre-exponential factor 1 [dimless/dimTime]
        Ta1: activation temperature 1 [K]
        A2 : pre-exponential factor 2 [dimless/dimTime]
        Ta2: activation temperature 2 [K]

    Reaction rate: RRC = A1*exp(-Ta1/T) + A2*exp(-Ta2/T) * (1 - rho/rho0)

SourceFiles
    autocatalysis.C

\*---------------------------------------------------------------------------*/

#ifndef autocatalysisReactionRate_H
#define autocatalysisReactionRate_H

#include "reactionRateModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace reactionRateModels
{

/*---------------------------------------------------------------------------*\
                         Class autocatalysis Declaration
\*---------------------------------------------------------------------------*/

class autocatalysis
:
    public reactionRateModel
{
    // Private Data

        //- Pre-exponential factor 1 [dimless/dimTime]
        dimensionedScalar A1_;

        //- Activation temperature 1 [K]
        dimensionedScalar Ta1_;

        //- Pre-exponential factor 2 [dimless/dimTime]
        dimensionedScalar A2_;

        //- Activation temperature 2 [K]
        dimensionedScalar Ta2_;


public:

    //- Runtime type information
    TypeName("autocatalysis");


    // Constructors

        //- Construct from density and dictionary
        autocatalysis
        (
            const volScalarField& rho,
            const dictionary& rDict
        );


    //- Destructor
    virtual ~autocatalysis() = default;


    // Member Functions

        //- Compute reaction rate constant field
        virtual tmp<volScalarField> RRC
        (
            const volScalarField& rho,
            const volScalarField& T
        ) const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict) override;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace reactionRateModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
