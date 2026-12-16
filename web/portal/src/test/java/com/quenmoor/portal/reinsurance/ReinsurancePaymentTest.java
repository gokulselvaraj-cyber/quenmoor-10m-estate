/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePaymentTest - generated from the policy administration domain model; maintained by hand since 2011-12-23.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that allocates reinsurance payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1999-05-15
 */
public class ReinsurancePaymentTest {

    private ReinsurancePaymentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsurancePaymentValidator();
    }

    @Test
    void rejectsMissingPaymentNo() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for payment no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingPerilCode() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingReserveAmount() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingQuantity() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ReinsurancePaymentDto dto = new ReinsurancePaymentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    /**
     * Reinsurance payment archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePaymentWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance payment loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePaymentWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance payment recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePaymentWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
