# Copyright (C) 2002-2025 CERN for the benefit of the ATLAS collaboration

# Core import(s).
from AthenaConfiguration.AllConfigFlags import initConfigFlags
from AthenaConfiguration.MainServicesConfig import MainServicesCfg

# I/O import(s).
from AthenaPoolCnvSvc.PoolReadConfig import PoolReadCfg

# xAOD import(s).
from xAODTruthCnv.TruthFixersConfig import TruthParticleFixerAlgCfg

# Local import(s).
from TruthFixIssue.TruthFixIssueConfig import TruthParticleLinkPrinterAlgCfg

# System import(s).
import os
import sys


if __name__ == '__main__':

    # Set up the job's flags.
    flags = initConfigFlags()
    flags.Exec.MaxEvents = 10
    flags.Input.Files = [
        "%s/ASG/DAOD_PHYS/p6697/mc23_13p6TeV.601229.PhPy8EG_A14_ttbar_hdamp258p75_SingleLep.deriv.DAOD_PHYS.e8514_e8528_s4162_s4114_r15540_r15516_p6697/DAOD_PHYS.43700597._000577.pool.root.1" %
        os.environ.get('ATLAS_REFERENCE_DATA',
                       '/cvmfs/atlas-nightlies.cern.ch/repo/data/data-art')]
    flags.fillFromArgs()
    flags.lock()

    # Set up the main services.
    acc = MainServicesCfg(flags)

    # Set up the input file reading.
    acc.merge(PoolReadCfg(flags))

    # Set up the AOD fixing algorithm.
    for cont in ['TruthElectrons', 'TruthMuons', 'TruthBottom', 'TruthBoson',
                 'TruthTaus']:
        acc.merge(TruthParticleFixerAlgCfg(
            flags, name='%sFixer' % cont, container=cont))
        pass

    # Set up the truth printing algorithm(s).
    acc.merge(TruthParticleLinkPrinterAlgCfg(
        flags, name='TruthElectronsPrinter', Container='TruthElectrons'))
    acc.merge(TruthParticleLinkPrinterAlgCfg(
        flags, name='TruthMuonsPrinter', Container='TruthMuons'))

    # Run the configuration.
    sys.exit(acc.run().isFailure())
