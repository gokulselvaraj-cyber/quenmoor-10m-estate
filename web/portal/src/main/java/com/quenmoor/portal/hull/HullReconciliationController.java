/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullReconciliationController - generated from the policy administration domain model; maintained by hand since 2023-05-17.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that recalculates hull reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2013-04-08
 */
@RestController
@RequestMapping("/api/v1/hull-reconciliation")
public class HullReconciliationController {

    private final HullReconciliationService service;

    public HullReconciliationController(HullReconciliationService service) {
        this.service = service;
    }

    @GetMapping("/{reconciliationNo}")
    public ResponseEntity<List<HullReconciliation>> get(@PathVariable String reconciliationNo) {
        List<HullReconciliation> found = service.lookup(reconciliationNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Hull reconciliation reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAppetite(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinTolerance2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull reconciliation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull reconciliation enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullReconciliationWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
