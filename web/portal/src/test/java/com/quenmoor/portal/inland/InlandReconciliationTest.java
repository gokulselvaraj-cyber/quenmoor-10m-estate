/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReconciliationTest - generated from the policy administration domain model; maintained by hand since 1995-10-12.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that enriches inland reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2006-08-03
 */
public class InlandReconciliationTest {

    private InlandReconciliationValidator validator;

    @BeforeEach
    void setUp() {
        validator = new InlandReconciliationValidator();
    }

    @Test
    void rejectsMissingReconciliationNo() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reconciliation no");
    }

    @Test
    void rejectsMissingInlandRef() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for inland ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingContactEmail() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for contact email");
    }

    @Test
    void rejectsMissingStatusCode() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingNetAmount() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingLineCount() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingBrokerRef() {
        InlandReconciliationDto dto = new InlandReconciliationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    /**
     * Inland reconciliation flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinAuthority(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland reconciliation loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinCapacity3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland reconciliation posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinAuthority2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland reconciliation enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinAppetite3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland reconciliation loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReconciliationWithinTolerance2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
