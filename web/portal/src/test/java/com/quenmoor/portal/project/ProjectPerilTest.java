/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPerilTest - generated from the policy administration domain model; maintained by hand since 2001-05-28.
 */
package com.quenmoor.portal.project;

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
 * Component that enriches project peril after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2002-05-10
 */
public class ProjectPerilTest {

    private ProjectPerilValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectPerilValidator();
    }

    @Test
    void rejectsMissingPerilNo() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingSettlementDate() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingVesselName() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingContainerCount() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingGrossAmount() {
        ProjectPerilDto dto = new ProjectPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    /**
     * Project peril recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinCapacity(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinTolerance(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinCapacity2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinCapacity3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project peril approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinCapacity4(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project peril approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinAppetite(BigDecimal grossAmount) {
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
     * Project peril allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinCapacity5(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinAppetite2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinAuthority2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project peril reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinAppetite3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project peril archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinLimit2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project peril allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPerilWithinLimit3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
