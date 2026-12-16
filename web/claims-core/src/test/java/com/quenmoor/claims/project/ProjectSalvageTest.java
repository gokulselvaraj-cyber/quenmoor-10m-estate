/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSalvageTest - generated from the policy administration domain model; maintained by hand since 1999-02-04.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that enriches project salvage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2018-12-18
 */
public class ProjectSalvageTest {

    private ProjectSalvageValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectSalvageValidator();
    }

    @Test
    void rejectsMissingSalvageNo() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for salvage no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingSumInsured() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingRemarks() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingSettlementDate() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingTreatyRef() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        ProjectSalvageDto dto = new ProjectSalvageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    /**
     * Project salvage validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinTolerance3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinLimit2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinTolerance4(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinAuthority3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinLimit3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project salvage extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSalvageWithinLimit4(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
