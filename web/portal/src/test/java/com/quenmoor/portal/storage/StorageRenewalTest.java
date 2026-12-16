/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRenewalTest - generated from the policy administration domain model; maintained by hand since 1999-06-05.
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
 * Component that reverses storage renewal when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2022-08-15
 */
public class StorageRenewalTest {

    private StorageRenewalValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageRenewalValidator();
    }

    @Test
    void rejectsMissingRenewalNo() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for renewal no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingContainerCount() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingVoyageRef() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingLineCount() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingTreatyRef() {
        StorageRenewalDto dto = new StorageRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    /**
     * Storage renewal recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAppetite2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage renewal flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage renewal allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance2(BigDecimal deductibleAmount) {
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
     * Storage renewal approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance3(BigDecimal deductibleAmount) {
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
     * Storage renewal validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAuthority2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage renewal recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAuthority3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
