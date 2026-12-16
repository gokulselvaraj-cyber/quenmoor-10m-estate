/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetPerilTest - generated from the policy administration domain model; maintained by hand since 2006-08-22.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that enriches fleet peril for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-03-07
 */
public class FleetPerilTest {

    private FleetPerilValidator validator;

    @BeforeEach
    void setUp() {
        validator = new FleetPerilValidator();
    }

    @Test
    void rejectsMissingPerilNo() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril no");
    }

    @Test
    void rejectsMissingFleetRef() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for fleet ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingPerilCode() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingTaxAmount() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingSumInsured() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingSettlementDate() {
        FleetPerilDto dto = new FleetPerilDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    /**
     * Fleet peril enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPerilWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet peril screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPerilWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet peril reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPerilWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet peril approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPerilWithinAppetite3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet peril re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetPerilWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
