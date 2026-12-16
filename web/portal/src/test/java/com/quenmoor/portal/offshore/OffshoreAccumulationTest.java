/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAccumulationTest - generated from the policy administration domain model; maintained by hand since 2019-05-16.
 */
package com.quenmoor.portal.offshore;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that recalculates offshore accumulation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2019-02-05
 */
public class OffshoreAccumulationTest {

    private OffshoreAccumulationValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreAccumulationValidator();
    }

    @Test
    void rejectsMissingAccumulationNo() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for accumulation no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingCargoClass() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo class");
    }

    @Test
    void rejectsMissingSurveyorRef() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for surveyor ref");
    }

    @Test
    void rejectsMissingLienFlag() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingInsuredName() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingStatusCode() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingBrokerRef() {
        OffshoreAccumulationDto dto = new OffshoreAccumulationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    /**
     * Offshore accumulation re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit(int accumulationNo) {
        final int limit = 50;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit2(int accumulationNo) {
        final int limit = 20000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAuthority(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinTolerance(int accumulationNo) {
        final int limit = 250;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite2(int accumulationNo) {
        final int limit = 1000;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinLimit3(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAuthority2(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

    /**
     * Offshore accumulation allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAccumulationWithinAppetite3(int accumulationNo) {
        final int limit = 10;
        if (accumulationNo < 0) {
            return false;
        }
        return accumulationNo <= limit;
    }

}
