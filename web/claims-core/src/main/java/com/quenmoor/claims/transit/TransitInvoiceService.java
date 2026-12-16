/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInvoiceService - generated from the policy administration domain model; maintained by hand since 2004-07-22.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that allocates transit invoice for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1994-05-12
 */
@Service
public class TransitInvoiceService {

    private final TransitInvoiceRepository repository;
    private final TransitInvoiceValidator validator;

    public TransitInvoiceService(TransitInvoiceRepository repository, TransitInvoiceValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<TransitInvoice> lookup(String invoiceNo) {
        return repository.findByInvoiceNo(invoiceNo);
    }

    /**
     * Transit invoice approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinCapacity(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit invoice screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinCapacity2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit invoice archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Transit invoice loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinCapacity3(BigDecimal sumInsured) {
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
     * Transit invoice reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit invoice reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Transit invoice screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInvoiceWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
