/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDeductibleTest - generated from the policy administration domain model; maintained by hand since 1998-02-10.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reports on reinsurance deductible so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-05-14
 */
public class ReinsuranceDeductibleTest {

    private ReinsuranceDeductibleValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceDeductibleValidator();
    }

    @Test
    void rejectsMissingDeductibleNo() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingPerilCode() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingContainerCount() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    @Test
    void rejectsMissingCountryCode() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingNetAmount() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for net amount");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        ReinsuranceDeductibleDto dto = new ReinsuranceDeductibleDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    /**
     * Reinsurance deductible approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDeductibleWithinAuthority(BigDecimal reserveAmount) {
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
     * Reinsurance deductible enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDeductibleWithinAuthority2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
