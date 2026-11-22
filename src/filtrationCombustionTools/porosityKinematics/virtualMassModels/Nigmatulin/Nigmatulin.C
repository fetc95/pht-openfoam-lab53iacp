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

\*---------------------------------------------------------------------------*/

#include "Nigmatulin.H"
#include "addToRunTimeSelectionTable.H"
#include "fvc.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
namespace virtualMassModels
{
    defineTypeNameAndDebug(Nigmatulin, 0);
    addToRunTimeSelectionTable
    (
        virtualMassModel,
        Nigmatulin,
        dictionary
    );
}
}

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::virtualMassModels::Nigmatulin::Nigmatulin
(
    const dictionary& dict,
    const porosityKinematics& pK
)
:
    virtualMassModel(dict, pK),
    chi_(dict.getOrDefault<scalar>("chi",0.5))
{
    Info<< "    Using Nigmatulin virtual mass model with chi = " 
        << chi_ << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volVectorField>
Foam::virtualMassModels::Nigmatulin::VM
(
    const volScalarField& rho,
    const volVectorField& U
) const
{
    // Calculate material derivative: dU/dt + (U·∇)U
    tmp<volVectorField> tMaterialDeriv = fvc::ddt(U) + (U & fvc::grad(U));
    
    // VM = Porosity * rho * chi * (1 - Porosity) * (dU/dt + (U·∇)U)
    tmp<volVectorField> tVM = Porosity_ * rho * chi_ * (1.0 - Porosity_) * tMaterialDeriv;
    
    // Multiply by material derivative
//    tVM.ref() *= tMaterialDeriv;
    
    return tVM;
}


bool Foam::virtualMassModels::Nigmatulin::read
(
    const dictionary& dict
)
{
    virtualMassModel::read(dict);
    
    chi_ = dict.get<scalar>("chi");
    
    return true;
}


// ************************************************************************* //
