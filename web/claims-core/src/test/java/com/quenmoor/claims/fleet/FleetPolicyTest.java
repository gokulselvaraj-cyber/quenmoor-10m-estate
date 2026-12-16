/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPolicyTest - generated from the policy administration domain model; maintained by hand since 2022-07-09.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that posts fleet policy ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1996-04-08
 */
public class FleetPolicyTest {

    private FleetPolicyValidator validator;

    @BeforeEach
    void setUp() {
        validator = new FleetPolicyValidator();
    }

    @Test
    void rejectsMissingPolicyNo() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for policy no");
    }

    @Test
    void rejectsMissingFleetRef() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for fleet ref");
    }

    @Test
    void rejectsMissingRemarks() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingCountryCode() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingVesselName() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingGrossAmount() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingCreatedTs() {
        FleetPolicyDto dto = new FleetPolicyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    /**
     * Fleet policy reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPolicyWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
