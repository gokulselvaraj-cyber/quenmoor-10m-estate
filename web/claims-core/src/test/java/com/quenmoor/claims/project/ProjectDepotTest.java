/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDepotTest - generated from the policy administration domain model; maintained by hand since 2010-11-22.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that posts project depot before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2021-08-26
 */
public class ProjectDepotTest {

    private ProjectDepotValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectDepotValidator();
    }

    @Test
    void rejectsMissingDepotNo() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for depot no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingNetAmount() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingReserveAmount() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingPerilCode() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingVoyageRef() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingGrossAmount() {
        ProjectDepotDto dto = new ProjectDepotDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    /**
     * Project depot reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDepotWithinTolerance(BigDecimal netAmount) {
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
