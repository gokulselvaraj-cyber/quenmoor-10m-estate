/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSurveyorTest - generated from the policy administration domain model; maintained by hand since 2008-03-19.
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
 * Component that reconciles project surveyor when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1995-01-02
 */
public class ProjectSurveyorTest {

    private ProjectSurveyorValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectSurveyorValidator();
    }

    @Test
    void rejectsMissingSurveyorNo() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingInsuredName() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingQuantity() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        ProjectSurveyorDto dto = new ProjectSurveyorDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    /**
     * Project surveyor posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSurveyorWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
