/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityContainerTest - generated from the policy administration domain model; maintained by hand since 2018-08-06.
 */
package com.quenmoor.portal.liability;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reconciles liability container for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1994-10-16
 */
public class LiabilityContainerTest {

    private LiabilityContainerValidator validator;

    @BeforeEach
    void setUp() {
        validator = new LiabilityContainerValidator();
    }

    @Test
    void rejectsMissingContainerNo() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container no");
    }

    @Test
    void rejectsMissingLiabilityRef() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for liability ref");
    }

    @Test
    void rejectsMissingInsuredName() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured name");
    }

    @Test
    void rejectsMissingLienFlag() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingRemarks() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingPerilCode() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    @Test
    void rejectsMissingSettlementDate() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        LiabilityContainerDto dto = new LiabilityContainerDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    /**
     * Liability container re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit(int containerNo) {
        final int limit = 10;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinCapacity(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

    /**
     * Liability container recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityContainerWithinLimit2(int containerNo) {
        final int limit = 1000;
        if (containerNo < 0) {
            return false;
        }
        return containerNo <= limit;
    }

}
