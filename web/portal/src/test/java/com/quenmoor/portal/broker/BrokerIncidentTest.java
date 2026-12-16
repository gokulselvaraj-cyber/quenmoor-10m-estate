/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerIncidentTest - generated from the policy administration domain model; maintained by hand since 2007-06-02.
 */
package com.quenmoor.portal.broker;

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
 * Component that posts broker incident ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2002-10-17
 */
public class BrokerIncidentTest {

    private BrokerIncidentValidator validator;

    @BeforeEach
    void setUp() {
        validator = new BrokerIncidentValidator();
    }

    @Test
    void rejectsMissingIncidentNo() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for incident no");
    }

    @Test
    void rejectsMissingBrokerRef() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingCreatedTs() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingExpiryDate() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for expiry date");
    }

    @Test
    void rejectsMissingEffectiveDate() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for effective date");
    }

    @Test
    void rejectsMissingCurrencyCode() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for currency code");
    }

    @Test
    void rejectsMissingStatusCode() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for status code");
    }

    @Test
    void rejectsMissingSettlementDate() {
        BrokerIncidentDto dto = new BrokerIncidentDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for settlement date");
    }

    /**
     * Broker incident reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinLimit3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinLimit4(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker incident approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerIncidentWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
