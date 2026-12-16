/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRouteTest - generated from the policy administration domain model; maintained by hand since 2000-01-03.
 */
package com.quenmoor.claims.storage;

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
 * Component that loads storage route for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2017-10-01
 */
public class StorageRouteTest {

    private StorageRouteValidator validator;

    @BeforeEach
    void setUp() {
        validator = new StorageRouteValidator();
    }

    @Test
    void rejectsMissingRouteNo() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for route no");
    }

    @Test
    void rejectsMissingStorageRef() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for storage ref");
    }

    @Test
    void rejectsMissingGrossAmount() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingPortOfDischarge() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of discharge");
    }

    @Test
    void rejectsMissingReserveAmount() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for reserve amount");
    }

    @Test
    void rejectsMissingBrokerRef() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingUpdatedTs() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for updated ts");
    }

    @Test
    void rejectsMissingRemarks() {
        StorageRouteDto dto = new StorageRouteDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    /**
     * Storage route reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRouteWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Storage route flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRouteWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
