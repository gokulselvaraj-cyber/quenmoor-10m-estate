/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInsuredTest - generated from the policy administration domain model; maintained by hand since 2009-07-09.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that archives cargo insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2021-05-03
 */
public class CargoInsuredTest {

    private CargoInsuredValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoInsuredValidator();
    }

    @Test
    void rejectsMissingInsuredNo() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for insured no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingCountryCode() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for country code");
    }

    @Test
    void rejectsMissingVesselName() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for vessel name");
    }

    @Test
    void rejectsMissingBrokerRef() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingLienFlag() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        CargoInsuredDto dto = new CargoInsuredDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    /**
     * Cargo insured recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInsuredWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Cargo insured archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoInsuredWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
