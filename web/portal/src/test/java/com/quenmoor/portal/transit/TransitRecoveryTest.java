/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRecoveryTest - generated from the policy administration domain model; maintained by hand since 2006-01-14.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that archives transit recovery so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2012-10-22
 */
public class TransitRecoveryTest {

    private TransitRecoveryValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitRecoveryValidator();
    }

    @Test
    void rejectsMissingRecoveryNo() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for recovery no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingBrokerRef() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingCreatedBy() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingCountryCode() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingGrossAmount() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingLineCount() {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    /**
     * Transit recovery reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit recovery reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit recovery approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
