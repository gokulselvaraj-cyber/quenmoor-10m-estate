/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectExclusionTest - generated from the policy administration domain model; maintained by hand since 2006-03-02.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reconciles project exclusion after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2021-12-21
 */
public class ProjectExclusionTest {

    private ProjectExclusionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectExclusionValidator();
    }

    @Test
    void rejectsMissingExclusionNo() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for exclusion no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingLineCount() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingTreatyRef() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingVesselName() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingTaxAmount() {
        ProjectExclusionDto dto = new ProjectExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    /**
     * Project exclusion loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExclusionWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project exclusion enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectExclusionWithinAppetite(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
