/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitTreatyTest - generated from the policy administration domain model; maintained by hand since 2024-06-28.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that approves transit treaty for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-08-11
 */
public class TransitTreatyTest {

    private TransitTreatyValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitTreatyValidator();
    }

    @Test
    void rejectsMissingTreatyNo() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingVoyageRef() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingCountryCode() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingPriority() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingTreatyRef() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingCreatedBy() {
        TransitTreatyDto dto = new TransitTreatyDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    /**
     * Transit treaty recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitTreatyWithinAuthority(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit treaty reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitTreatyWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
