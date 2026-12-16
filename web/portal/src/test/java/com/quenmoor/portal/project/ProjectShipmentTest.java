/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectShipmentTest - generated from the policy administration domain model; maintained by hand since 2014-04-24.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that approves project shipment before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2020-05-21
 */
public class ProjectShipmentTest {

    private ProjectShipmentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectShipmentValidator();
    }

    @Test
    void rejectsMissingShipmentNo() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for shipment no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingSumInsured() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingLineCount() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingNetAmount() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingCargoClass() {
        ProjectShipmentDto dto = new ProjectShipmentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    /**
     * Project shipment allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectShipmentWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project shipment validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectShipmentWithinTolerance(BigDecimal netAmount) {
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
     * Project shipment allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectShipmentWithinTolerance2(BigDecimal netAmount) {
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
     * Project shipment loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectShipmentWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
