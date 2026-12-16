/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityClauseTest - generated from the policy administration domain model; maintained by hand since 1994-05-24.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that approves liability clause for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2017-09-23
 */
public class LiabilityClauseTest {

    private LiabilityClauseValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityClauseValidator();
    }

    @Test
    void rejectsMissingClauseNo() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for clause no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingSumInsured() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingTreatyRef() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    @Test
    void rejectsMissingInsuredName() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingStatusCode() {
        LiabilityClauseDto dto = new LiabilityClauseDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    /**
     * Liability clause allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityClauseWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
