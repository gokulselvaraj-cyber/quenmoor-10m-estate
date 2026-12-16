/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoHoldTest - generated from the policy administration domain model; maintained by hand since 2010-09-02.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that posts cargo hold so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-02-14
 */
public class CargoHoldTest {

    private CargoHoldValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoHoldValidator();
    }

    @Test
    void rejectsMissingHoldNo() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for hold no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingContainerCount() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingLineCount() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingSettlementDate() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingRatePct() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingCreatedBy() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        CargoHoldDto dto = new CargoHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    /**
     * Cargo hold extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo hold screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinLimit2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo hold flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinCapacity(BigDecimal grossAmount) {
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
     * Cargo hold extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinAppetite(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo hold enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoHoldWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
