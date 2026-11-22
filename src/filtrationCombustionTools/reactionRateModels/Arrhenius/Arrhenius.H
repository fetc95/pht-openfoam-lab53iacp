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
    Foam::reactionRateModels::Arrhenius

Description
    Arrhenius reaction rate model.

    Parameters:
    - coeffs: two values [A, Ta]
        A  : pre-exponential factor [dimless/dimTime]
        Ta : activation temperature [K]

    Reaction rate: RRC = A * exp(-Ta/T)

SourceFiles
    Arrhenius.C

\*---------------------------------------------------------------------------*/

#ifndef ArrheniusReactionRate_H
#define ArrheniusReactionRate_H

#include "reactionRateModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace reactionRateModels
{

/*---------------------------------------------------------------------------*\
                           Class Arrhenius Declaration
\*---------------------------------------------------------------------------*/

class Arrhenius
:
    public reactionRateModel
{
    // Private Data

        //- Pre-exponential factor [dimless/dimTime]
        dimensionedScalar A_;

        //- Activation temperature [K]
        dimensionedScalar Ta_;


public:

    //- Runtime type information
    TypeName("Arrhenius");


    // Constructors

        //- Construct from density and dictionary
        Arrhenius
        (
            const volScalarField& rho,
            const dictionary& rDict
        );


    //- Destructor
    virtual ~Arrhenius() = default;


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
