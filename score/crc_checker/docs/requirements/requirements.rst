..
   # *******************************************************************************
   # Copyright (c) 2026 Contributors to the Eclipse Foundation
   #
   # See the NOTICE file(s) distributed with this work for additional
   # information regarding copyright ownership.
   #
   # This program and the accompanying materials are made available under the
   # terms of the Apache License Version 2.0 which is available at
   # https://www.apache.org/licenses/LICENSE-2.0
   #
   # SPDX-License-Identifier: Apache-2.0
   # *******************************************************************************

CRC Checker Requirements
########################

.. document:: CRC Checker Requirements
   :id: doc__crc_checker_requirements
   :status: draft
   :version: 1
   :safety: ASIL_B
   :security: NO
   :realizes: wp__requirements_comp[version==1]
   :tags: crc_checker

Functional Requirements
=======================

.. comp_req:: CRC-32 computation
   :id: comp_req__crc_checker__compute
   :reqtype: Functional
   :security: NO
   :safety: ASIL_B
   :derived_from: feat_req__example_feature__example_req
   :status: valid
   :version: 1
   :satisfied_by: comp__crc_checker

   The component shall compute the CRC-32 (IEEE 802.3, reflected polynomial 0xEDB88320,
   initial value 0xFFFFFFFF, final XOR 0xFFFFFFFF) of a given byte buffer.

.. comp_req:: CRC-32 verification
   :id: comp_req__crc_checker__verify
   :reqtype: Functional
   :security: NO
   :safety: ASIL_B
   :derived_from: feat_req__example_feature__example_req
   :status: valid
   :version: 1
   :satisfied_by: comp__crc_checker

   The component shall report a mismatch when the computed CRC-32 of a buffer differs from
   the expected value, and when a null buffer with non-zero length is given.

.. comp_req:: Startup self-test
   :id: comp_req__crc_checker__startup_selftest
   :reqtype: Functional
   :security: NO
   :safety: ASIL_B
   :status: valid
   :version: 1
   :satisfied_by: comp__crc_checker

   The component shall provide a self-test that checks the CRC-32 implementation against the
   standard check value 0xCBF43926 for the input "123456789".

   Note: Mitigation for FMEA entry comp_saf_fmea__crc_checker__wrong_result.

Assumptions of Use
==================

.. aou_req:: Self-test before use
   :id: aou_req__crc_checker__run_selftest
   :reqtype: Process
   :security: NO
   :safety: ASIL_B
   :status: valid
   :version: 1

   The component user shall call the self-test at startup and shall not use the component if
   the self-test fails.
