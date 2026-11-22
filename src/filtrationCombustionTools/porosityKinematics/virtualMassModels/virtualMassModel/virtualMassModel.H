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
    Foam::virtualMassModel

Description
    Abstract base class for virtual mass models in porous media.

SourceFiles
    virtualMassModel.C

\*---------------------------------------------------------------------------*/

#ifndef virtualMassModel_H
#define virtualMassModel_H

#include "volFields.H"
#include "dictionary.H"
#include "runTimeSelectionTables.H"
#include "fvMesh.H"

namespace Foam
{

// Forward declaration
class porosityKinematics;

/*---------------------------------------------------------------------------*\
                       Class virtualMassModel Declaration
\*---------------------------------------------------------------------------*/

class virtualMassModel
{
protected:

    // Protected Data

        //- Reference to porosity kinematics
        const porosityKinematics& pK_;

        //- Reference to mesh
        const fvMesh& mesh_;

        //- Reference to porosity field
        const volScalarField& Porosity_;


public:

    //- Runtime type information
    TypeName("virtualMassModel");


    // Declare runtime constructor selection table

        declareRunTimeSelectionTable
        (
            autoPtr,
            virtualMassModel,
            dictionary,
            (
                const dictionary& dict,
                const porosityKinematics& pK
            ),
            (dict, pK)
        );


    // Constructors

        //- Construct from dictionary and porosity kinematics
        virtualMassModel
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );

        //- Destructor
        virtual ~virtualMassModel() = default;


    // Selectors

        //- Select constructed from dictionary and porosity kinematics
        static autoPtr<virtualMassModel> New
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    // Member Functions

        //- Compute virtual mass coefficient [kg/(m^3)]
        virtual tmp<volVectorField> VM
        (
            const volScalarField& rho,
            const volVectorField& U
        ) const = 0;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
