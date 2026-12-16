/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCessionTest - generated from the policy administration domain model; maintained by hand since 2005-04-16.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that loads hull cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-06-03
 */
public class HullCessionTest {

    private HullCessionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new HullCessionValidator();
    }

    @Test
    void rejectsMissingCessionNo() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cession no");
    }

    @Test
    void rejectsMissingHullRef() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for hull ref");
    }

    @Test
    void rejectsMissingRemarks() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingPerilCode() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingTaxAmount() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingPriority() {
        HullCessionDto dto = new HullCessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    /**
     * Hull cession screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCessionWithinLimit(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull cession reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCessionWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull cession re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCessionWithinCapacity2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
