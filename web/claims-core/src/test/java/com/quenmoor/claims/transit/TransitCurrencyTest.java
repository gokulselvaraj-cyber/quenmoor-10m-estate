/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCurrencyTest - generated from the policy administration domain model; maintained by hand since 1996-04-14.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that validates transit currency before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2014-12-27
 */
public class TransitCurrencyTest {

    private TransitCurrencyValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitCurrencyValidator();
    }

    @Test
    void rejectsMissingCurrencyNo() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingCargoClass() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingTaxAmount() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingTreatyRef() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingContainerCount() {
        TransitCurrencyDto dto = new TransitCurrencyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    /**
     * Transit currency archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit currency reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit currency re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit currency posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit currency re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinCapacity3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit currency validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCurrencyWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
