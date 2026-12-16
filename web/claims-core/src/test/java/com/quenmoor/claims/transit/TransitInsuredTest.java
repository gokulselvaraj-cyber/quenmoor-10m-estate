/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredTest - generated from the policy administration domain model; maintained by hand since 2009-04-14.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that flags transit insured so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2014-06-01
 */
public class TransitInsuredTest {

    private TransitInsuredValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitInsuredValidator();
    }

    @Test
    void rejectsMissingInsuredNo() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingRemarks() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingSettlementDate() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingCreatedBy() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        TransitInsuredDto dto = new TransitInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    /**
     * Transit insured recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAppetite(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity2(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance2(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity3(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity4(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinTolerance3(int insuredNo) {
        final int limit = 20000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

}
