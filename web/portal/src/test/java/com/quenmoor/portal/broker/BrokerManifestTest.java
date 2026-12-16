/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerManifestTest - generated from the policy administration domain model; maintained by hand since 2022-06-18.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reverses broker manifest for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-09-06
 */
public class BrokerManifestTest {

    private BrokerManifestValidator validator;

    @BeforeEach
    void setUp() {
        validator = new BrokerManifestValidator();
    }

    @Test
    void rejectsMissingManifestNo() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for manifest no");
    }

    @Test
    void rejectsMissingBrokerRef() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingGrossWeightKg() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross weight kg");
    }

    @Test
    void rejectsMissingVoyageRef() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for voyage ref");
    }

    @Test
    void rejectsMissingCancelledFlag() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for cancelled flag");
    }

    @Test
    void rejectsMissingRatePct() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingContainerCount() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for container count");
    }

    @Test
    void rejectsMissingPerilCode() {
        BrokerManifestDto dto = new BrokerManifestDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for peril code");
    }

    /**
     * Broker manifest reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerManifestWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Broker manifest loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerManifestWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker manifest validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerManifestWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
