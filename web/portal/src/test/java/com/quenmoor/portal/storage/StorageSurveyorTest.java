/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSurveyorTest - generated from the policy administration domain model; maintained by hand since 2000-09-11.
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
 * Component that enriches storage surveyor so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2019-04-02
 */
public class StorageSurveyorTest {

    private StorageSurveyorValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageSurveyorValidator();
    }

    @Test
    void rejectsMissingSurveyorNo() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingNetAmount() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingReserveAmount() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingContainerCount() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingCreatedTs() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingTaxAmount() {
        StorageSurveyorDto dto = new StorageSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    /**
     * Storage surveyor loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit(BigDecimal taxAmount) {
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
     * Storage surveyor archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinCapacity(BigDecimal taxAmount) {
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
     * Storage surveyor approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite2(BigDecimal taxAmount) {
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
     * Storage surveyor recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAuthority(BigDecimal reserveAmount) {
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
     * Storage surveyor enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAuthority2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
