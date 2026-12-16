/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDeductibleTest - generated from the policy administration domain model; maintained by hand since 2007-01-10.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that validates fleet deductible for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-03-05
 */
public class FleetDeductibleTest {

    private FleetDeductibleValidator validator;

    @BeforeEach
    void setUp() {
        validator = new FleetDeductibleValidator();
    }

    @Test
    void rejectsMissingDeductibleNo() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible no");
    }

    @Test
    void rejectsMissingFleetRef() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for fleet ref");
    }

    @Test
    void rejectsMissingSumInsured() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingRatePct() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingCargoClass() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingLineCount() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingQuantity() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingVesselName() {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    /**
     * Fleet deductible flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinLimit(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
