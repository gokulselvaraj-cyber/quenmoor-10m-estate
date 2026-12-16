/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceStatementTest - generated from the policy administration domain model; maintained by hand since 2006-06-17.
 */
package com.quenmoor.claims.reinsurance;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates reinsurance statement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2010-05-18
 */
public class ReinsuranceStatementTest {

    private ReinsuranceStatementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceStatementValidator();
    }

    @Test
    void rejectsMissingStatementNo() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for statement no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingInsuredName() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingVesselName() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingCountryCode() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingStatusCode() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        ReinsuranceStatementDto dto = new ReinsuranceStatementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    /**
     * Reinsurance statement validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

}
