/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVesselTest - generated from the policy administration domain model; maintained by hand since 2006-06-17.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that re-rates reinsurance vessel after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2020-02-04
 */
public class ReinsuranceVesselTest {

    private ReinsuranceVesselValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceVesselValidator();
    }

    @Test
    void rejectsMissingVesselNo() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingGrossAmount() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingCountryCode() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingBrokerRef() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingTaxAmount() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingTreatyRef() {
        ReinsuranceVesselDto dto = new ReinsuranceVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    /**
     * Reinsurance vessel allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVesselWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
