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

#include "porosityKinematics.H"
#include "addToRunTimeSelectionTable.H"

// Models
#include "linear.H"
#include "LandauerLinear.H"
#include "TichaPabst.H"
#include "MaxwellEucken.H"
#include "CobleKingery.H"
#include "volConstant.H"
#include "surfConstant.H"
#include "power.H"
#include "DarcyForchheimer.H"
#include "Ergun.H"
#include "none.H"
#include "constant.H"
#include "simple.H"
#include "Nigmatulin.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
    defineTypeNameAndDebug(porosityKinematics, 0);
}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::porosityKinematics::porosityKinematics(const fvMesh& mesh)
:
    mesh_(mesh),
    Porosity_
    (
        IOobject
        (
            "Porosity",
            mesh_.time().timeName(),
            mesh_,
            IOobject::MUST_READ,
            IOobject::AUTO_WRITE
        ),
        mesh_
    ),
    Porosity0_
    (
        IOobject
        (
            "Porosity0",
            mesh_.time().constant(),
            mesh_,
            IOobject::MUST_READ,
            IOobject::NO_WRITE
        ),
        mesh_
    ),
    interphaseProperties_
    (
        IOobject
        (
            "interphaseProperties",
            mesh_.time().constant(),
            mesh_,
//            IOobject::MUST_READ_IF_MODIFIED,
			IOobject::MUST_READ,
            IOobject::NO_WRITE
        )
    )
{
    Info<< "Creating porosityKinematics\n" << endl;
	
	if(Porosity0_.headerOk())
	{
	    Info<< "Field Porosity0 not found in time directory" << mesh_.time().timeName() << "." << endl
            << "Assuming initital porosity as Porosity field from time " << mesh_.time().timeName() << "." << endl;
	}

    // Create models
    const dictionary& relKappaDict = 
        interphaseProperties_.subDict("relativeThermalConductivityModel");
    relativeKappaModel_ = relativeThermalConductivityModel::New
    (
        relKappaDict,
        *this
    );

    const dictionary& heatTransferDict = 
        interphaseProperties_.subDict("heatTransferModel");
    heatTransferModel_ = heatTransferModel::New
    (
        heatTransferDict,
        *this
    );

    const dictionary& dragDict = 
        interphaseProperties_.subDict("dragModel");
    dragModel_ = dragModel::New
    (
        dragDict,
        *this
    );

    const dictionary& virtualMassDict = 
        interphaseProperties_.subDict("virtualMassModel");
    virtualMassModel_ = virtualMassModel::New
    (
        virtualMassDict,
        *this
    );
	
	Info<< "" << endl;
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::tmp<Foam::volScalarField> Foam::porosityKinematics::relativeKappa() const
{
    return relativeKappaModel_->relativeKappa();
}


Foam::tmp<Foam::volScalarField> Foam::porosityKinematics::KH() const
{
    return heatTransferModel_->KH();
}


Foam::tmp<Foam::volScalarField> Foam::porosityKinematics::KD() const
{
    return dragModel_->KD();
}


Foam::tmp<Foam::volScalarField> Foam::porosityKinematics::KD2() const
{
    return dragModel_->KD2();
}


Foam::tmp<Foam::volVectorField> Foam::porosityKinematics::VM
(
    const volScalarField& rho,
    const volVectorField& U
) const
{
    return virtualMassModel_->VM(rho, U);
}


bool Foam::porosityKinematics::read()
{
/*    if (interphaseProperties_.readIfModified())
//	if (regIOobject::read())
    {
        // Recreate models
        const dictionary& relKappaDict = 
            interphaseProperties_.subDict("relativeThermalConductivityModel");
        relativeKappaModel_->read(relKappaDict);

        const dictionary& heatTransferDict = 
            interphaseProperties_.subDict("heatTransferModel");
        heatTransferModel_->read(heatTransferDict);

        const dictionary& dragDict = 
            interphaseProperties_.subDict("dragModel");
        dragModel_->read(dragDict);

        const dictionary& virtualMassDict = 
            interphaseProperties_.subDict("virtualMassModel");
        virtualMassModel_->read(virtualMassDict);
		
        Info<< "porosityKinematics: models updated from dictionary" << endl;
        return true;
    }*/

    return false;
}


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //
