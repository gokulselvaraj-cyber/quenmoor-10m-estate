/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoSettlementTest - generated from the policy administration domain model; maintained by hand since 2012-08-22.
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
 * Component that recalculates cargo settlement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-10-08
 */
public class CargoSettlementTest {

    private CargoSettlementValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoSettlementValidator();
    }

    @Test
    void rejectsMissingSettlementNo() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingSumInsured() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingVoyageRef() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingTaxAmount() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for tax amount");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingSettlementDate() {
        CargoSettlementDto dto = new CargoSettlementDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    /**
     * Cargo settlement screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSettlementWithinTolerance(BigDecimal sumInsured) {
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
     * Cargo settlement reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoSettlementWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
