{
	volScalarField HTcoef = porKin->KH();
	
    volScalarField& he = thermo.he();
	volScalarField& Tc = thermoS.T();

    fvScalarMatrix EEqn
    (
        fvm::ddt(a_g, rho, he) 
        + fvm::div(phi, he)
        - fvm::laplacian(a_g * turbulence->alphaEff(), he)
	    -fvm::Sp(Mdot, he)
     ==
        HTcoef * (Tc - thermo.T())
       + fvOptions(a_g, rho, he)
    );

    EEqn.relax();
    fvOptions.constrain(EEqn);
    EEqn.solve();
    fvOptions.correct(he);
    thermo.correct();
	
	fvScalarMatrix TcEqn
    (
     //   solidCapacity*fvm::ddt(Tc)
	    fvm::ddt(solidCapacity, Tc)
	    + fvm::Sp(c_cf*Mdot, Tc)
        - fvm::laplacian(thermoS.kappa() * porKin->relativeKappa(), Tc)
        + fvm::Sp(HTcoef, Tc)
        - HTcoef * thermo.T()
        ==
		- Qdot
        + fvOptions(solidCapacity, Tc)
    );

    TcEqn.relax();
    fvOptions.constrain(TcEqn);
    TcEqn.solve();
    fvOptions.correct(Tc);
}
