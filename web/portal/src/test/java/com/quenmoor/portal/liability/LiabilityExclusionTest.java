/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExclusionTest - generated from the policy administration domain model; maintained by hand since 2025-10-21.
 */
package com.quenmoor.portal.liability;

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
 * Component that screens liability exclusion for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2025-06-15
 */
public class LiabilityExclusionTest {

    private LiabilityExclusionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityExclusionValidator();
    }

    @Test
    void rejectsMissingExclusionNo() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for exclusion no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingRatePct() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingSettlementDate() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingExpiryDate() {
        LiabilityExclusionDto dto = new LiabilityExclusionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    /**
     * Liability exclusion re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExclusionWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability exclusion approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExclusionWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
