/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInvoiceTest - generated from the policy administration domain model; maintained by hand since 2005-08-14.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.junit.jupiter.api.BeforeEach;
import org.junit.jupiter.api.Test;
import static org.junit.jupiter.api.Assertions.*;

/**
 * Component that reverses transit invoice so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-02-22
 */
public class TransitInvoiceTest {

    private TransitInvoiceValidator validator;

    @BeforeEach
    void setUp() {
        validator = new TransitInvoiceValidator();
    }

    @Test
    void rejectsMissingInvoiceNo() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for invoice no");
    }

    @Test
    void rejectsMissingTransitRef() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for transit ref");
    }

    @Test
    void rejectsMissingQuantity() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for quantity");
    }

    @Test
    void rejectsMissingCreatedTs() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for created ts");
    }

    @Test
    void rejectsMissingLienFlag() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for lien flag");
    }

    @Test
    void rejectsMissingRatePct() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for rate pct");
    }

    @Test
    void rejectsMissingSumInsured() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for sum insured");
    }

    @Test
    void rejectsMissingPortOfLoading() {
        TransitInvoiceDto dto = new TransitInvoiceDto();
        List<String> errors = validator.validate(dto);
        assertFalse(errors.isEmpty(), "expected a message for port of loading");
    }

    /**
     * Transit invoice enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinAuthority(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit invoice validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinLimit(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit invoice recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinAuthority2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Transit invoice enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinAuthority3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
