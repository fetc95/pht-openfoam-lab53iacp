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
    Foam::porosityKinematics

Description
    Class for defining kinematic properties of porous media.
    Creates and manages models for relative thermal conductivity,
    heat transfer, drag, and virtual mass.

SourceFiles
    porosityKinematics.C

\*---------------------------------------------------------------------------*/

#ifndef porosityKinematics_H
#define porosityKinematics_H

#include "fvMesh.H"
#include "volFields.H"
#include "IOdictionary.H"
#include "autoPtr.H"

// Forward declarations of model interfaces
namespace Foam
{
    class relativeThermalConductivityModel;
    class heatTransferModel;
    class dragModel;
    class virtualMassModel;
}

// Include model interfaces
#include "relativeThermalConductivityModel.H"
#include "heatTransferModel.H"
#include "dragModel.H"
#include "virtualMassModel.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                      Class porosityKinematics Declaration
\*---------------------------------------------------------------------------*/

class porosityKinematics
{
    // Private Data

        //- Reference to mesh
        const fvMesh& mesh_;

        //- Porosity field
        volScalarField Porosity_;

       //- Initial porosity field (for power model)
        volScalarField Porosity0_;

         //- Dictionary with interphase properties
        IOdictionary interphaseProperties_;

        //- Relative thermal conductivity model
        autoPtr<relativeThermalConductivityModel> relativeKappaModel_;

        //- Heat transfer model
        autoPtr<heatTransferModel> heatTransferModel_;

        //- Drag model
        autoPtr<dragModel> dragModel_;

        //- Virtual mass model
        autoPtr<virtualMassModel> virtualMassModel_;


public:

    //- Runtime type information
    TypeName("porosityKinematics");


    // Constructors

        //- Construct from mesh
        porosityKinematics(const fvMesh& mesh);

        //- No copy construct
        porosityKinematics(const porosityKinematics&) = delete;

        //- No copy assignment
        void operator=(const porosityKinematics&) = delete;


    // Destructor
    virtual ~porosityKinematics() = default;


    // Member Functions

        // Access

            //- Return const reference to mesh
            const fvMesh& mesh() const
            {
                return mesh_;
            }

            //- Return const reference to porosity field
            const volScalarField& Porosity() const
            {
                return Porosity_;
            }

            //- Return reference to porosity field
            volScalarField& Porosity()
            {
                return Porosity_;
            }

            //- Return const reference to initial porosity field
            const volScalarField& Porosity0() const
            {
                return Porosity0_;
            }

            //- Return reference to initial porosity field
            volScalarField& Porosity0()
            {
                return Porosity0_;
            }

            //- Return const reference to interphase properties dictionary
            const IOdictionary& interphaseProperties() const
            {
                return interphaseProperties_;
            }

        // Model access

            //- Return relative thermal conductivity model
            const relativeThermalConductivityModel& relativeKappaModel() const
            {
                return relativeKappaModel_();
            }

            //- Return heat transfer model
            const heatTransferModel& heatTransfer() const
            {
                return heatTransferModel_();
            }

            //- Return drag model
            const dragModel& drag() const
            {
                return dragModel_();
            }

            //- Return virtual mass model
            const virtualMassModel& virtualMass() const
            {
                return virtualMassModel_();
            }

        // Convenience methods that delegate to models

            //- Return relative thermal conductivity
            tmp<volScalarField> relativeKappa() const;

            //- Return heat transfer coefficient [W/(m^3 K)]
            tmp<volScalarField> KH() const;

            //- Return linear drag coefficient [1/m^2]
            tmp<volScalarField> KD() const;

            //- Return inertial drag coefficient [1/m]
            tmp<volScalarField> KD2() const;

            //- Compute virtual mass coefficient
            tmp<volVectorField> VM
            (
                const volScalarField& rho,
                const volVectorField& U
            ) const;

            //- Read models if dictionary changed
            virtual bool read();
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
