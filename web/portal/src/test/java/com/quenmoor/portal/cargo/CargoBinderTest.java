/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoBinderTest - generated from the policy administration domain model; maintained by hand since 2013-07-20.
 */
package com.quenmoor.portal.cargo;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that loads cargo binder for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2008-04-10
 */
public class CargoBinderTest {

    private CargoBinderValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoBinderValidator();
    }

    @Test
    void rejectsMissingBinderNo() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for binder no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingContainerCount() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingStatusCode() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingContactEmail() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for contact email");
    }

    @Test
    void rejectsMissingRemarks() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingLineCount() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for line count");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        CargoBinderDto dto = new CargoBinderDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    /**
     * Cargo binder allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinCapacity(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo binder reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinLimit(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo binder reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo binder screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinAppetite(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo binder reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinAuthority2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo binder recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinAuthority3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo binder recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoBinderWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
