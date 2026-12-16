/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCommissionTest - generated from the policy administration domain model; maintained by hand since 2014-09-19.
 */
package com.quenmoor.claims.reinsurance;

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
 * Component that reconciles reinsurance commission so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2005-08-28
 */
public class ReinsuranceCommissionTest {

    private ReinsuranceCommissionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ReinsuranceCommissionValidator();
    }

    @Test
    void rejectsMissingCommissionNo() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for commission no");
    }

    @Test
    void rejectsMissingReinsuranceRef() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reinsurance ref");
    }

    @Test
    void rejectsMissingRatePct() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingCreatedBy() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingSettlementDate() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingCreatedTs() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        ReinsuranceCommissionDto dto = new ReinsuranceCommissionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    /**
     * Reinsurance commission archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCommissionWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance commission reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCommissionWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance commission recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCommissionWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Reinsurance commission extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCommissionWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
