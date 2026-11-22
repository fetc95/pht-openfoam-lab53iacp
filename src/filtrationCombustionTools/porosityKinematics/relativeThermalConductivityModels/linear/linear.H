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
    Foam::relativeThermalConductivityModels::linear

Description
    Linear model for relative thermal conductivity:
    \f[
        \kappa_r = 1 - \phi
    \f]
    where \f$\phi\f$ is porosity.

SourceFiles
    linear.C

\*---------------------------------------------------------------------------*/

#ifndef linearRelativeThermalConductivity_H
#define linearRelativeThermalConductivity_H

#include "relativeThermalConductivityModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace relativeThermalConductivityModels
{

/*---------------------------------------------------------------------------*\
                            Class linear Declaration
\*---------------------------------------------------------------------------*/

class linear
:
    public relativeThermalConductivityModel
{
public:

    //- Runtime type information
    TypeName("linear");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        linear
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~linear() = default;


    // Member Functions

        //- Return relative thermal conductivity
        virtual tmp<volScalarField> relativeKappa() const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace relativeThermalConductivityModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
