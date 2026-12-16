/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreSalvageTest - generated from the policy administration domain model; maintained by hand since 2012-09-04.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that enriches offshore salvage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2024-09-02
 */
public class OffshoreSalvageTest {

    private OffshoreSalvageValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreSalvageValidator();
    }

    @Test
    void rejectsMissingSalvageNo() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for salvage no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingQuantity() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingPerilCode() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingVoyageRef() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingCountryCode() {
        OffshoreSalvageDto dto = new OffshoreSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    /**
     * Offshore salvage posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreSalvageWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore salvage reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreSalvageWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
