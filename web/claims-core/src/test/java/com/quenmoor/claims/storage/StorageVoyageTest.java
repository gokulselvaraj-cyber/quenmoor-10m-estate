/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageVoyageTest - generated from the policy administration domain model; maintained by hand since 1995-04-28.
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
 * Component that recalculates storage voyage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1999-08-22
 */
public class StorageVoyageTest {

    private StorageVoyageValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageVoyageValidator();
    }

    @Test
    void rejectsMissingVoyageNo() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingInsuredName() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingVoyageRef() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingLineCount() {
        StorageVoyageDto dto = new StorageVoyageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    /**
     * Storage voyage re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVoyageWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage voyage reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVoyageWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
