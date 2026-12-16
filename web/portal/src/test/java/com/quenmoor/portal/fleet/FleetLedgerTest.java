/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLedgerTest - generated from the policy administration domain model; maintained by hand since 2019-12-08.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that archives fleet ledger before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2003-10-14
 */
public class FleetLedgerTest {

    private FleetLedgerValidator validator;

    @BeforeEach
    void setUp() {
        validator = new FleetLedgerValidator();
    }

    @Test
    void rejectsMissingLedgerNo() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for ledger no");
    }

    @Test
    void rejectsMissingFleetRef() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for fleet ref");
    }

    @Test
    void rejectsMissingTreatyRef() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingVoyageRef() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingBrokerRef() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingLienFlag() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingVesselName() {
        FleetLedgerDto dto = new FleetLedgerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    /**
     * Fleet ledger archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority2(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinCapacity(int ledgerNo) {
        final int limit = 1000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite(int ledgerNo) {
        final int limit = 250;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority3(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

}
