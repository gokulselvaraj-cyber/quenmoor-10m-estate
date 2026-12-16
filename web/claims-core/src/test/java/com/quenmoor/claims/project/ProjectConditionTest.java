/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectConditionTest - generated from the policy administration domain model; maintained by hand since 2010-12-08.
 */
package com.quenmoor.claims.project;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates project condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2011-01-14
 */
public class ProjectConditionTest {

    private ProjectConditionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectConditionValidator();
    }

    @Test
    void rejectsMissingConditionNo() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for condition no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingStatusCode() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingInsuredName() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingPerilCode() {
        ProjectConditionDto dto = new ProjectConditionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    /**
     * Project condition archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
