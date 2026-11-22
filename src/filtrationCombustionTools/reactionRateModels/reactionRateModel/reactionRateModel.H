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
    Foam::reactionRateModel

Description
    Abstract base class for reaction rate constant models.

SourceFiles
    reactionRateModel.C
    reactionRateModelNew.C

\*---------------------------------------------------------------------------*/

#ifndef reactionRateModel_H
#define reactionRateModel_H

#include "volFields.H"
#include "dictionary.H"
#include "runTimeSelectionTables.H"
#include "fvMesh.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                       Class reactionRateModel Declaration
\*---------------------------------------------------------------------------*/

class reactionRateModel
{
protected:

    // Protected Data

        //- Reference to mesh
        const fvMesh& mesh_;

        //- Initial density field (rho0)
        volScalarField rho0_;

        //- Dictionary for rate constant parameters
        const dictionary dict_;


public:

    //- Runtime type information
    TypeName("reactionRateModel");


    // Declare runtime constructor selection table

        declareRunTimeSelectionTable
        (
            autoPtr,
            reactionRateModel,
            dictionary,
            (
                const volScalarField& rho,
                const dictionary& rDict
            ),
            (rho, rDict)
        );


    // Constructors

        //- Construct from density field and dictionary
        reactionRateModel
        (
            const volScalarField& rho,
            const dictionary& rDict
        );

        //- No copy construct
        reactionRateModel(const reactionRateModel&) = delete;

        //- No copy assignment
        void operator=(const reactionRateModel&) = delete;


    // Selectors

        //- Select constructed from density and dictionary
        static autoPtr<reactionRateModel> New
        (
            const volScalarField& rho,
            const dictionary& rDict
        );


    // Destructor
    virtual ~reactionRateModel() = default;


    // Member Functions

        //- Return const reference to initial density field
        const volScalarField& rho0() const
        {
            return rho0_;
        }

        //- Return const reference to model dictionary
        const dictionary& dict() const
        {
            return dict_;
        }

        //- Compute reaction rate constant field
        virtual tmp<volScalarField> RRC
        (
            const volScalarField& rho,
            const volScalarField& T
        ) const = 0;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
