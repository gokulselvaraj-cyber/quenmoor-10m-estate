/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRenewalTest - generated from the policy administration domain model; maintained by hand since 2005-06-02.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that screens offshore renewal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-04-02
 */
public class OffshoreRenewalTest {

    private OffshoreRenewalValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreRenewalValidator();
    }

    @Test
    void rejectsMissingRenewalNo() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for renewal no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingPriority() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingCreatedBy() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingSumInsured() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingTaxAmount() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingExpiryDate() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingRatePct() {
        OffshoreRenewalDto dto = new OffshoreRenewalDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    /**
     * Offshore renewal approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRenewalWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore renewal reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRenewalWithinTolerance(BigDecimal deductibleAmount) {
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
