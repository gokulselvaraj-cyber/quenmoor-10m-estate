/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoEndorsementTest - generated from the policy administration domain model; maintained by hand since 2017-01-28.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that archives cargo endorsement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1999-03-07
 */
public class CargoEndorsementTest {

    private CargoEndorsementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoEndorsementValidator();
    }

    @Test
    void rejectsMissingEndorsementNo() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for endorsement no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingNetAmount() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingPriority() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    @Test
    void rejectsMissingContainerCount() {
        CargoEndorsementDto dto = new CargoEndorsementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    /**
     * Cargo endorsement re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo endorsement re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo endorsement extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinCapacity(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo endorsement loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinLimit2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo endorsement flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinAuthority(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Cargo endorsement validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinAuthority2(BigDecimal netAmount) {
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
     * Cargo endorsement allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinLimit3(BigDecimal netAmount) {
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
     * Cargo endorsement reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Cargo endorsement reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoEndorsementWithinAppetite2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
