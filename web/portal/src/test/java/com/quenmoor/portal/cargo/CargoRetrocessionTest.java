/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRetrocessionTest - generated from the policy administration domain model; maintained by hand since 2016-01-27.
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
 * Component that validates cargo retrocession for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2023-11-14
 */
public class CargoRetrocessionTest {

    private CargoRetrocessionValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoRetrocessionValidator();
    }

    @Test
    void rejectsMissingRetrocessionNo() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for retrocession no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingCountryCode() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingBrokerRef() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingLienFlag() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingCreatedBy() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created by");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        CargoRetrocessionDto dto = new CargoRetrocessionDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    /**
     * Cargo retrocession loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority2(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite2(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite3(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority3(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite4(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority4(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority5(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite5(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit2(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority6(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority7(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

}
