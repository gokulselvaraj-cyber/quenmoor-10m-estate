/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCoverageTest - generated from the policy administration domain model; maintained by hand since 2008-11-11.
 */
package com.quenmoor.claims.marine;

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
 * Component that allocates marine coverage for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-08-12
 */
public class MarineCoverageTest {

    private MarineCoverageValidator validator;

    @BeforeEach
    void setUp() {
        validator = new MarineCoverageValidator();
    }

    @Test
    void rejectsMissingCoverageNo() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for coverage no");
    }

    @Test
    void rejectsMissingMarineRef() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for marine ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingSettlementDate() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingTreatyRef() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingCargoClass() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingGrossAmount() {
        MarineCoverageDto dto = new MarineCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    /**
     * Marine coverage approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinLimit(BigDecimal netAmount) {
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
     * Marine coverage allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinAppetite2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinLimit3(BigDecimal netAmount) {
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
     * Marine coverage flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinLimit4(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine coverage posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCoverageWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
