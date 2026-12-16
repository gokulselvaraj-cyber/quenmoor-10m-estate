/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullDeductibleTest - generated from the policy administration domain model; maintained by hand since 1995-07-25.
 */
package com.quenmoor.portal.hull;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that extracts hull deductible for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-07-02
 */
public class HullDeductibleTest {

    private HullDeductibleValidator validator;

    @BeforeEach
    void setUp() {
        validator = new HullDeductibleValidator();
    }

    @Test
    void rejectsMissingDeductibleNo() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible no");
    }

    @Test
    void rejectsMissingHullRef() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for hull ref");
    }

    @Test
    void rejectsMissingPerilCode() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingInsuredName() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingExpiryDate() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingLineCount() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingVesselName() {
        HullDeductibleDto dto = new HullDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    /**
     * Hull deductible archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullDeductibleWithinLimit(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull deductible approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullDeductibleWithinAppetite(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull deductible re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullDeductibleWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull deductible extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullDeductibleWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
