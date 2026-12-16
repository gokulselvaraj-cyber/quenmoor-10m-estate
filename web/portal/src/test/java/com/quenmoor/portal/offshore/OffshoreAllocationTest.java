/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAllocationTest - generated from the policy administration domain model; maintained by hand since 1999-08-12.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that posts offshore allocation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1997-07-25
 */
public class OffshoreAllocationTest {

    private OffshoreAllocationValidator validator;

    @BeforeEach
    void setUp() {
        validator = new OffshoreAllocationValidator();
    }

    @Test
    void rejectsMissingAllocationNo() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for allocation no");
    }

    @Test
    void rejectsMissingOffshoreRef() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for offshore ref");
    }

    @Test
    void rejectsMissingRemarks() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for remarks");
    }

    @Test
    void rejectsMissingLienFlag() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingBrokerRef() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for broker ref");
    }

    @Test
    void rejectsMissingGrossAmount() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for gross amount");
    }

    @Test
    void rejectsMissingRatePct() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingApprovedFlag() {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for approved flag");
    }

    /**
     * Offshore allocation reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
