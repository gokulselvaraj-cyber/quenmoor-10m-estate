/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceShipmentTest - generated from the policy administration domain model; maintained by hand since 2000-08-18.
 */
package com.quenmoor.portal.reinsurance;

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
 * Component that reports on reinsurance shipment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-01-04
 */
public class ReinsuranceShipmentTest {

    private ReinsuranceShipmentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceShipmentValidator();
    }

    @Test
    void rejectsMissingShipmentNo() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for shipment no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingCreatedTs() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingNetAmount() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingPriority() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingContactEmail() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for contact email");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        ReinsuranceShipmentDto dto = new ReinsuranceShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    /**
     * Reinsurance shipment reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinLimit(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance shipment posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance shipment posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance shipment reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinLimit2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance shipment posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance shipment posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceShipmentWithinLimit3(BigDecimal netAmount) {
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
