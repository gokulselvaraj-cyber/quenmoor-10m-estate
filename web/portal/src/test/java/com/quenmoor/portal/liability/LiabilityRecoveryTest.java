/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityRecoveryTest - generated from the policy administration domain model; maintained by hand since 1995-12-04.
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
 * Component that recalculates liability recovery after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2015-06-14
 */
public class LiabilityRecoveryTest {

    private LiabilityRecoveryValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityRecoveryValidator();
    }

    @Test
    void rejectsMissingRecoveryNo() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for recovery no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingCreatedBy() {
        LiabilityRecoveryDto dto = new LiabilityRecoveryDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    /**
     * Liability recovery re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRecoveryWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability recovery flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityRecoveryWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
