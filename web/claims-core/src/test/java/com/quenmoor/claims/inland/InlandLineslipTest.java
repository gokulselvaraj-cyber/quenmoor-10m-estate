/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandLineslipTest - generated from the policy administration domain model; maintained by hand since 2000-05-20.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that extracts inland lineslip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2001-03-27
 */
public class InlandLineslipTest {

    private InlandLineslipValidator validator;

    @BeforeEach
    void setUp() {
        validator = new InlandLineslipValidator();
    }

    @Test
    void rejectsMissingLineslipNo() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lineslip no");
    }

    @Test
    void rejectsMissingInlandRef() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for inland ref");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    @Test
    void rejectsMissingPriority() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for priority");
    }

    @Test
    void rejectsMissingBrokerRef() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingStatusCode() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingLineCount() {
        InlandLineslipDto dto = new InlandLineslipDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    /**
     * Inland lineslip reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland lineslip recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinAuthority(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
