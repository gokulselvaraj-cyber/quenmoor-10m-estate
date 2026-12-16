/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullHoldTest - generated from the policy administration domain model; maintained by hand since 2019-12-23.
 */
package com.quenmoor.portal.hull;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that re-rates hull hold for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-08-18
 */
public class HullHoldTest {

    private HullHoldValidator validator;

    @BeforeEach
    void setUp() {
        validator = new HullHoldValidator();
    }

    @Test
    void rejectsMissingHoldNo() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for hold no");
    }

    @Test
    void rejectsMissingHullRef() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for hull ref");
    }

    @Test
    void rejectsMissingContactEmail() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for contact email");
    }

    @Test
    void rejectsMissingSettlementDate() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingRemarks() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingPriority() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingLineCount() {
        HullHoldDto dto = new HullHoldDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    /**
     * Hull hold approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit4(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit5(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAuthority(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinLimit6(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinAppetite(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity3(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinTolerance3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull hold posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity4(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Hull hold re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullHoldWithinCapacity5(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
