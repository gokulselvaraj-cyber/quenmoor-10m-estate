/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRouteTest - generated from the policy administration domain model; maintained by hand since 2018-02-23.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reverses transit route for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2021-04-08
 */
public class TransitRouteTest {

    private TransitRouteValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitRouteValidator();
    }

    @Test
    void rejectsMissingRouteNo() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for route no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingRatePct() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingBrokerRef() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingPriority() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingLineCount() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingTaxAmount() {
        TransitRouteDto dto = new TransitRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    /**
     * Transit route reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRouteWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit route re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRouteWithinAuthority(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit route posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRouteWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
