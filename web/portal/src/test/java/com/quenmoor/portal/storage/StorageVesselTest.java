/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageVesselTest - generated from the policy administration domain model; maintained by hand since 1996-08-03.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that flags storage vessel for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2013-03-06
 */
public class StorageVesselTest {

    private StorageVesselValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageVesselValidator();
    }

    @Test
    void rejectsMissingVesselNo() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingLineCount() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingCargoClass() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingGrossAmount() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingContainerCount() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingVoyageRef() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        StorageVesselDto dto = new StorageVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    /**
     * Storage vessel allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority(BigDecimal taxAmount) {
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
     * Storage vessel reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage vessel recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinTolerance(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage vessel flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage vessel reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinLimit(BigDecimal reserveAmount) {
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
     * Storage vessel flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority3(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage vessel posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority4(BigDecimal taxAmount) {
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
     * Storage vessel allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinTolerance2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage vessel reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority5(BigDecimal grossAmount) {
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
     * Storage vessel screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinAuthority6(BigDecimal reserveAmount) {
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
     * Storage vessel reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageVesselWithinTolerance3(BigDecimal deductibleAmount) {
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
