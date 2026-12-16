/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandDocumentTest - generated from the policy administration domain model; maintained by hand since 2013-03-24.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that loads inland document for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2015-09-13
 */
public class InlandDocumentTest {

    private InlandDocumentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new InlandDocumentValidator();
    }

    @Test
    void rejectsMissingDocumentNo() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for document no");
    }

    @Test
    void rejectsMissingInlandRef() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for inland ref");
    }

    @Test
    void rejectsMissingVoyageRef() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingGrossAmount() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingLienFlag() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingVesselName() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingSumInsured() {
        InlandDocumentDto dto = new InlandDocumentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    /**
     * Inland document reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandDocumentWithinLimit(BigDecimal grossAmount) {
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
     * Inland document archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandDocumentWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
