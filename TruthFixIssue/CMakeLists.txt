# Copyright (C) 2002-2025 CERN for the benefit of the ATLAS collaboration

# The name of the package.
atlas_subdir( TruthFixIssue )

# Component(s) in the package.
atlas_add_component( TruthFixIssue
   src/*.h src/*.cxx src/components/*.cxx
   LINK_LIBRARIES AthenaBaseComps StoreGateLib xAODTruth )

# Install files from the package.
atlas_install_python_modules( python/*.py )
