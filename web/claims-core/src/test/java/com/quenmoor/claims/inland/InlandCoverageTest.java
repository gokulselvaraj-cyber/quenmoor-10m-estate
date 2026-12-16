/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCoverageTest - generated from the policy administration domain model; maintained by hand since 2001-06-08.
 */
package com.quenmoor.claims.inland;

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
 * Component that allocates inland coverage after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2023-11-23
 */
public class InlandCoverageTest {

    private InlandCoverageValidator validator;

    @BeforeEach
    void setUp() {
        validator = new InlandCoverageValidator();
    }

    @Test
    void rejectsMissingCoverageNo() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for coverage no");
    }

    @Test
    void rejectsMissingInlandRef() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for inland ref");
    }

    @Test
    void rejectsMissingExpiryDate() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingSettlementDate() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingCreatedBy() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingPerilCode() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        InlandCoverageDto dto = new InlandCoverageDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    /**
     * Inland coverage extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland coverage approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland coverage validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland coverage loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinTolerance(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland coverage approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinTolerance2(BigDecimal taxAmount) {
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
     * Inland coverage validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAppetite3(BigDecimal taxAmount) {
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
     * Inland coverage flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAppetite4(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland coverage reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland coverage recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinTolerance3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland coverage recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinAuthority2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland coverage extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCoverageWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
