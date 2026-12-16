/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInstalmentTest - generated from the policy administration domain model; maintained by hand since 2019-06-22.
 */
package com.quenmoor.portal.project;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that flags project instalment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-08-05
 */
public class ProjectInstalmentTest {

    private ProjectInstalmentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectInstalmentValidator();
    }

    @Test
    void rejectsMissingInstalmentNo() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for instalment no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingTreatyRef() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingCountryCode() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    /**
     * Project instalment approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity2(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance2(int instalmentNo) {
        final int limit = 20000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance3(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite2(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

}
