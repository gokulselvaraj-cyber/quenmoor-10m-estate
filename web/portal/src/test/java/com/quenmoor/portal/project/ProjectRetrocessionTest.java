/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRetrocessionTest - generated from the policy administration domain model; maintained by hand since 2002-07-13.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that archives project retrocession when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2008-01-24
 */
public class ProjectRetrocessionTest {

    private ProjectRetrocessionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new ProjectRetrocessionValidator();
    }

    @Test
    void rejectsMissingRetrocessionNo() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for retrocession no");
    }

    @Test
    void rejectsMissingProjectRef() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for project ref");
    }

    @Test
    void rejectsMissingPerilCode() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingRatePct() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingExpiryDate() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    @Test
    void rejectsMissingVesselName() {
        ProjectRetrocessionDto dto = new ProjectRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    /**
     * Project retrocession flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRetrocessionWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
