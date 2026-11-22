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
    Foam::reactionRateModels::constant

Description
    Constant reaction rate model.

    Returns a constant value specified by 'value' [dimless/dimTime].

SourceFiles
    constant.C

\*---------------------------------------------------------------------------*/

#ifndef constantReactionRate_H
#define constantReactionRate_H

#include "reactionRateModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace reactionRateModels
{

/*---------------------------------------------------------------------------*\
                           Class constant Declaration
\*---------------------------------------------------------------------------*/

class constant
:
    public reactionRateModel
{
    // Private Data

        //- Constant value [dimless/dimTime]
        dimensionedScalar value_;


public:

    //- Runtime type information
    TypeName("constant");


    // Constructors

        //- Construct from density and dictionary
        constant
        (
            const volScalarField& rho,
            const dictionary& rDict
        );


    //- Destructor
    virtual ~constant() = default;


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
