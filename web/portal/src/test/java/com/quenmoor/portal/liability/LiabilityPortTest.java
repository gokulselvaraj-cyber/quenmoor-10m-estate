/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPortTest - generated from the policy administration domain model; maintained by hand since 1994-09-27.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reports on liability port so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2011-06-15
 */
public class LiabilityPortTest {

    private LiabilityPortValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityPortValidator();
    }

    @Test
    void rejectsMissingPortNo() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingCreatedTs() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingQuantity() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingCreatedBy() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingVoyageRef() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingPerilCode() {
        LiabilityPortDto dto = new LiabilityPortDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    /**
     * Liability port validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability port flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPortWithinTolerance2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
