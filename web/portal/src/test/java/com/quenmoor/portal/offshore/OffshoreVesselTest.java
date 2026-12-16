/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreVesselTest - generated from the policy administration domain model; maintained by hand since 1994-04-20.
 */
package com.quenmoor.portal.offshore;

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
 * Component that enriches offshore vessel ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2018-11-17
 */
public class OffshoreVesselTest {

    private OffshoreVesselValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreVesselValidator();
    }

    @Test
    void rejectsMissingVesselNo() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingCreatedBy() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingSettlementDate() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingPerilCode() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingDeductibleAmount() {
        OffshoreVesselDto dto = new OffshoreVesselDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for deductible amount");
    }

    /**
     * Offshore vessel approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinCapacity(BigDecimal deductibleAmount) {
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
     * Offshore vessel archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinLimit(BigDecimal deductibleAmount) {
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
     * Offshore vessel reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinTolerance(BigDecimal deductibleAmount) {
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
     * Offshore vessel posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore vessel reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinCapacity2(BigDecimal deductibleAmount) {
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
     * Offshore vessel reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore vessel allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreVesselWithinLimit3(BigDecimal deductibleAmount) {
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
