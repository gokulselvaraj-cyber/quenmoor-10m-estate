/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInvoiceTest - generated from the policy administration domain model; maintained by hand since 2016-09-07.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates storage invoice for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-06-04
 */
public class StorageInvoiceTest {

    private StorageInvoiceValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageInvoiceValidator();
    }

    @Test
    void rejectsMissingInvoiceNo() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for invoice no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingRatePct() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingLineCount() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingRemarks() {
        StorageInvoiceDto dto = new StorageInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    /**
     * Storage invoice enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInvoiceWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage invoice loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInvoiceWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage invoice archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInvoiceWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Storage invoice recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInvoiceWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage invoice reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInvoiceWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
