/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePaymentTest - generated from the policy administration domain model; maintained by hand since 2007-06-21.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that validates marine payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2002-07-13
 */
public class MarinePaymentTest {

    private MarinePaymentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new MarinePaymentValidator();
    }

    @Test
    void rejectsMissingPaymentNo() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for payment no");
    }

    @Test
    void rejectsMissingMarineRef() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for marine ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingExpiryDate() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingStatusCode() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingLineCount() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingCargoClass() {
        MarinePaymentDto dto = new MarinePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    /**
     * Marine payment loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePaymentWithinAuthority(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine payment re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePaymentWithinLimit(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine payment archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePaymentWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
