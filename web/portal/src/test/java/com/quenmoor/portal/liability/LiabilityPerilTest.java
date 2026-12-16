/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPerilTest - generated from the policy administration domain model; maintained by hand since 2016-06-27.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that loads liability peril before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2014-06-04
 */
public class LiabilityPerilTest {

    private LiabilityPerilValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityPerilValidator();
    }

    @Test
    void rejectsMissingPerilNo() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingTreatyRef() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingContactEmail() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for contact email");
    }

    @Test
    void rejectsMissingRemarks() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingPriority() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingStatusCode() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingInsuredName() {
        LiabilityPerilDto dto = new LiabilityPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    /**
     * Liability peril reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPerilWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability peril approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPerilWithinCapacity2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
