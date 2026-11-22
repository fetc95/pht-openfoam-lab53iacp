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
    Foam::heatTransferModels::linear

Description
    Calculates the volumetric interphase heat transfer coefficient as
    \f[
        \alpha = c(1-\phi)\alpha_s/d,
    \f]
    where \f$\phi\f$ is porosity,
	\f$d\f$ is particle diameter,
	\f$\alpha_s\f$ is surface heat transfer coefficient,
	\f$c\f$ is packing factor (default is 6 for dense packing of equal spheres).

SourceFiles
    linear.C

\*---------------------------------------------------------------------------*/

#ifndef surfConstantHeatTransfer_H
#define surfConstantHeatTransfer_H

#include "heatTransferModel.H"

namespace Foam
{
namespace heatTransferModels
{

class surfConstant : public heatTransferModel
{
    dimensionedScalar value_;
    dimensionedScalar d_;
    scalar coeff_;
    
public:
    TypeName("surfConstant");
    surfConstant(const dictionary&, const porosityKinematics&);
	virtual ~surfConstant() = default;
    virtual tmp<volScalarField> KH() const override;
    virtual bool read(const dictionary&);
};

}
}
#endif
