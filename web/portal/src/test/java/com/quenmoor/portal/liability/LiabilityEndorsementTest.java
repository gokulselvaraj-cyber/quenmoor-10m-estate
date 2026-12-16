/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityEndorsementTest - generated from the policy administration domain model; maintained by hand since 1999-12-03.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates liability endorsement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1995-05-19
 */
public class LiabilityEndorsementTest {

    private LiabilityEndorsementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityEndorsementValidator();
    }

    @Test
    void rejectsMissingEndorsementNo() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for endorsement no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingRemarks() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingCreatedBy() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingNetAmount() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingCountryCode() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        LiabilityEndorsementDto dto = new LiabilityEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    /**
     * Liability endorsement approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinAppetite2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinAuthority2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance4(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance5(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance6(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinLimit3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinAuthority3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability endorsement screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityEndorsementWithinTolerance7(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
