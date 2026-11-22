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
    Foam::heatTransferModels::power

Description
    Power-law model for heat transfer coefficient in porous media:
    \f[
        K_H = K_{H0} \left( \frac{1 - \phi}{1 - \phi_0} \right)^b
    \f]
    where \f$\phi\f$ is porosity, \f$\phi_0\f$ is initial porosity,
    \f$K_{H0}\f$ is reference heat transfer coefficient, and
    \f$b\f$ is dimensionless exponent.

SourceFiles
    power.C

\*---------------------------------------------------------------------------*/

#ifndef powerHeatTransfer_H
#define powerHeatTransfer_H

#include "heatTransferModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{
namespace heatTransferModels
{

/*---------------------------------------------------------------------------*\
                           Class power Declaration
\*---------------------------------------------------------------------------*/

class power
:
    public heatTransferModel
{
    // Private Data

        //- Dimensionless exponent b
        scalar b_;

        //- Reference heat transfer coefficient [W/(m^3 K)]
        dimensionedScalar KH0_;

        //- Name of the initial porosity field
        word Porosity0FieldName_;

       volScalarField Porosity0_;

public:

    //- Runtime type information
    TypeName("power");


    // Constructors

        //- Construct from dictionary and porosity kinematics
        power
        (
            const dictionary& dict,
            const porosityKinematics& pK
        );


    //- Destructor
    virtual ~power() = default;


    // Member Functions

        //- Return heat transfer coefficient [W/(m^3 K)]
        virtual tmp<volScalarField> KH() const override;

        //- Read model coefficients if changed
        virtual bool read(const dictionary& dict);
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace heatTransferModels
} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
