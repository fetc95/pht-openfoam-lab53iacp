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
    Foam::virtualMassModels::Nigmatulin

Description
    Nigmatulin model for virtual mass in porous media:
    \f[
        VM = \phi \rho \chi (1 - \phi) \left( \frac{\partial U}{\partial t} 
             + (U \cdot \nabla) U \right)
    \f]
    where \f$\phi\f$ is porosity, \f$\rho\f$ is density,
    \f$\chi\f$ is dimensionless coefficient, and \f$U\f$ is velocity.
	Default chi = 0.5 for equal spherical particles.

SourceFiles
    Nigmatulin.C

\*---------------------------------------------------------------------------*/

#ifndef NigmatulinVirtualMass_H
#define NigmatulinVirtualMass_H

#include "virtualMassModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace virtualMassModels
{

/*---------------------------------------------------------------------------*\
                         Class Nigmatulin Declaration
\*---------------------------------------------------------------------------*/

class Nigmatulin
:
    public virtualMassModel
{
    // Private Data

        //- Dimensionless coefficient chi
        scalar chi_;


public:

    //- Runtime type information
    TypeName("Nigmatulin");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        Nigmatulin
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~Nigmatulin() = default;


    // Member Functions

        //- Compute virtual mass coefficient [kg/(m^3)]
        virtual tmp<volVectorField> VM
        (
            const volScalarField& rho,
            const volVectorField& U
        ) const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace virtualMassModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
