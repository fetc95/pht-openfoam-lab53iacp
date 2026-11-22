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
    Foam::virtualMassModels::Constant

Description
    Constant model for virtual mass in porous media:
    \f[
        VM = C \left( \frac{\partial U}{\partial t} 
             + (U \cdot \nabla) U \right)
    \f]
    where \f$C\f$ is user supplied constant density and \f$U\f$ is velocity.

SourceFiles
    Nigmatulin.C

\*---------------------------------------------------------------------------*/

#ifndef constantVirtualMass_H
#define constantVirtualMass_H

#include "virtualMassModel.H"

namespace Foam
{
namespace virtualMassModels
{

class constant : public virtualMassModel
{
    dimensionedScalar value_;
    
public:
    TypeName("constant");
    constant(const dictionary&, const porosityKinematics&);
	virtual ~constant() = default;
    virtual tmp<volVectorField> VM(const volScalarField& rho, const volVectorField& U) const override;
    virtual bool read(const dictionary&);
};

}
}
#endif
