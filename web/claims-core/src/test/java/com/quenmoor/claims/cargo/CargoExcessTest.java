/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoExcessTest - generated from the policy administration domain model; maintained by hand since 1997-12-12.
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
 * Component that extracts cargo excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2010-04-10
 */
public class CargoExcessTest {

    private CargoExcessValidator validator;

    @BeforeEach
    void setUp() {
        validator = new CargoExcessValidator();
    }

    @Test
    void rejectsMissingExcessNo() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for excess no");
    }

    @Test
    void rejectsMissingCargoRef() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cargo ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingBrokerRef() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingSettlementDate() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingTreatyRef() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for treaty ref");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        CargoExcessDto dto = new CargoExcessDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    /**
     * Cargo excess extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoExcessWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
