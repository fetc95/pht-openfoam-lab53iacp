// Solve the Momentum equation

volVectorField virtualMass = porKin->VM(rho, U);
volTensorField dev2U("dev2U",a_g*turbulence->muEff()*dev2(T(fvc::grad(U))));
//surfaceVectorField dev2U("dev2U", fvc::flux(turbulence->muEff()*dev2(T(fvc::grad(U)))));

tmp<fvVectorMatrix> tUEqn
(
      
    fvm::ddt(a_g, rho, U) 
    + fvm::div(phi, U)
    + virtualMass
	+ fvm::Sp((porKin->KD() * turbulence->muEff() + rho * porKin->KD2() * mag(a_g*U))*a_g*a_g, U)
//  + MRF.DDt(rho, U)
//  - fvm::laplacian(a_g*thermo.mu(), U)
//    + turbulence->divDevRhoReff(U)
	- fvc::div(dev2U)
	- fvm::laplacian(a_g*turbulence->muEff(), U)
 ==
    a_g*rho*gu
    + fvOptions(a_g, rho, U)
);

fvVectorMatrix& UEqn = tUEqn.ref();

UEqn.relax();

fvOptions.constrain(UEqn);

if (pimple.momentumPredictor())
{
    solve(UEqn == -a_g*fvc::grad(p));
//    solve(UEqn == -fvc::grad(p));

    fvOptions.correct(U);
//    K = 0.5*magSqr(U);
}
