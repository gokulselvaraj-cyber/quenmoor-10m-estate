/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAdjusterTest - generated from the policy administration domain model; maintained by hand since 2000-10-07.
 */
package com.quenmoor.portal.transit;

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
 * Component that recalculates transit adjuster for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-11-16
 */
public class TransitAdjusterTest {

    private TransitAdjusterValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitAdjusterValidator();
    }

    @Test
    void rejectsMissingAdjusterNo() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for adjuster no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingReserveAmount() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingCargoClass() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingLienFlag() {
        TransitAdjusterDto dto = new TransitAdjusterDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    /**
     * Transit adjuster reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAdjusterWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit adjuster reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAdjusterWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit adjuster re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAdjusterWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
