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
        VM = \phi \rho \left( \frac{\partial U}{\partial t} 
             + (U \cdot \nabla) U \right)
    \f]
    where \f$\rho\f$ is user supplied constant density,
    \f$\phi\f$ is porosity, and \f$U\f$ is velocity.

SourceFiles
    Nigmatulin.C

\*---------------------------------------------------------------------------*/

#ifndef simpleVirtualMass_H
#define simpleVirtualMass_H

#include "virtualMassModel.H"

namespace Foam
{
namespace virtualMassModels
{

class simple : public virtualMassModel
{
public:
    TypeName("simple");
    simple(const dictionary&, const porosityKinematics&);
	virtual ~simple() = default;
    virtual tmp<volVectorField> VM(const volScalarField& rho, const volVectorField& U) const override;
    virtual bool read(const dictionary&);
};

}
}
#endif
