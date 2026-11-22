/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2026 Author Name
    Copyright (C) 2026 OpenCFD Ltd.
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
    Foam::partialUniformValueFvPatchField

Description
    Set a uniform value weighted by the given field.
    The sought field is found by the set value divided by the field value.

Usage
    \table
        Property     | Description                  | Required | Default
        a            | filtering field              | yes |
        uniformValue | uniform value                | yes |
        value        | initial field value          | optional |
    \endtable

    Example of the boundary condition specification:
    \verbatim
    <patchName>
    {
        type            uniformFixedValue;
        a               Porosity;
        uniformValue    constant 0.2;
    }
    \endverbatim

Note
    The uniformValue entry is a PatchFunction1 type,
    able to describe time and spatial varying functions.
    The example above gives the usage for supplying a constant value.

    The \c value entry (optional) is used for the initial values.
    Otherwise the \c uniformValue is evaluated.
    In some cases (eg, coded or expression entries with references to other
    fields) this can be problematic and the \c value entry will be needed.

SourceFiles
    partialUniformValueFvPatchField.C

\*---------------------------------------------------------------------------*/

#ifndef partialUniformValueFvPatchField_H
#define partialUniformValueFvPatchField_H

#include "uniformFixedValueFvPatchField.H"
#include "volFields.H"

namespace Foam
{

template<class Type>
class partialUniformValueFvPatchField
:
    public uniformFixedValueFvPatchField<Type>
{
protected:

    //- Name of the multiplier field (e.g. "Porosity")
    word aName_;
    
    autoPtr<PatchFunction1<Type>> uValue_;

public:

    //- Runtime type information
    TypeName("partialUniformValue");

    //- Construct from patch and internal field
    partialUniformValueFvPatchField
    (
        const fvPatch&,
        const DimensionedField<Type, volMesh>&
    );

    //- Construct from patch, internal field and dictionary
    partialUniformValueFvPatchField
    (
        const fvPatch&,
        const DimensionedField<Type, volMesh>&,
        const dictionary&
    );

    //- Construct by mapping given partialUniformValueFvPatchField
    //  onto a new patch
    partialUniformValueFvPatchField
    (
        const partialUniformValueFvPatchField<Type>&,
        const fvPatch&,
        const DimensionedField<Type, volMesh>&,
        const fvPatchFieldMapper&
    );

    //- Construct as copy
    partialUniformValueFvPatchField
    (
        const partialUniformValueFvPatchField<Type>&
    );

    //- Construct as copy setting internal field reference
    partialUniformValueFvPatchField
    (
        const partialUniformValueFvPatchField<Type>&,
        const DimensionedField<Type, volMesh>&
    );

    //- Return a clone
    virtual tmp<fvPatchField<Type>> clone() const
    {
        return fvPatchField<Type>::Clone(*this);
    }

    //- Return a clone setting internal field reference
    virtual tmp<fvPatchField<Type>> clone
    (
        const DimensionedField<Type, volMesh>& iF
    ) const
    {
        return fvPatchField<Type>::Clone(*this, iF);
    }

    //- Update the coefficients associated with the patch field
    virtual void updateCoeffs();

    //- Write
    virtual void write(Ostream&) const;
};

} // End namespace Foam

#ifdef NoRepository
    #include "partialUniformValueFvPatchField.C"
#endif

#endif
