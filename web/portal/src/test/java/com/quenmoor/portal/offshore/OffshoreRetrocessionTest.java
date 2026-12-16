/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreRetrocessionTest - generated from the policy administration domain model; maintained by hand since 2008-08-05.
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
 * Component that reports on offshore retrocession so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1997-03-07
 */
public class OffshoreRetrocessionTest {

    private OffshoreRetrocessionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreRetrocessionValidator();
    }

    @Test
    void rejectsMissingRetrocessionNo() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for retrocession no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingLienFlag() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingQuantity() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingPriority() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingStatusCode() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingSettlementDate() {
        OffshoreRetrocessionDto dto = new OffshoreRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    /**
     * Offshore retrocession re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRetrocessionWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore retrocession extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreRetrocessionWithinAuthority(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
