/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRateTest - generated from the policy administration domain model; maintained by hand since 2022-06-04.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reverses project rate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2015-11-16
 */
public class ProjectRateTest {

    private ProjectRateValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectRateValidator();
    }

    @Test
    void rejectsMissingRateNo() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingVoyageRef() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingStatusCode() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingNetAmount() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        ProjectRateDto dto = new ProjectRateDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    /**
     * Project rate archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRateWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project rate flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRateWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project rate extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRateWithinCapacity3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
