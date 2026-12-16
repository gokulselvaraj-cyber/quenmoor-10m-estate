/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectStatementTest - generated from the policy administration domain model; maintained by hand since 2021-01-22.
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
 * Component that allocates project statement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2014-10-27
 */
public class ProjectStatementTest {

    private ProjectStatementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectStatementValidator();
    }

    @Test
    void rejectsMissingStatementNo() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for statement no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingLineCount() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingContainerCount() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingStatusCode() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingCargoClass() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ProjectStatementDto dto = new ProjectStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    /**
     * Project statement approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectStatementWithinLimit(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project statement extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectStatementWithinCapacity(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project statement archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectStatementWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
