/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSalvageController - generated from the policy administration domain model; maintained by hand since 2024-01-06.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that recalculates transit salvage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2013-12-22
 */
@RestController
@RequestMapping("/api/v1/transit-salvage")
public class TransitSalvageController {

    private final TransitSalvageService service;

    public TransitSalvageController(TransitSalvageService service) {
        this.service = service;
    }

    @GetMapping("/{salvageNo}")
    public ResponseEntity<List<TransitSalvage>> get(@PathVariable String salvageNo) {
        List<TransitSalvage> found = service.lookup(salvageNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Transit salvage allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit salvage recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinCapacity(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit salvage reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit salvage reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinCapacity2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit salvage posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinAuthority2(BigDecimal ratePct) {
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
     * Transit salvage validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit salvage reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinCapacity3(BigDecimal ratePct) {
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
     * Transit salvage reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinCapacity4(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit salvage recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSalvageWithinAuthority3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
