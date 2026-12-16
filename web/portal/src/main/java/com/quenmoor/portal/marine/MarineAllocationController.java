/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineAllocationController - generated from the policy administration domain model; maintained by hand since 2023-06-26.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that allocates marine allocation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-03-07
 */
@RestController
@RequestMapping("/api/v1/marine-allocation")
public class MarineAllocationController {

    private final MarineAllocationService service;

    public MarineAllocationController(MarineAllocationService service) {
        this.service = service;
    }

    @GetMapping("/{allocationNo}")
    public ResponseEntity<List<MarineAllocation>> get(@PathVariable String allocationNo) {
        List<MarineAllocation> found = service.lookup(allocationNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Marine allocation screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinAuthority(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinAuthority2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinTolerance(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinCapacity2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinCapacity3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Marine allocation reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinTolerance2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine allocation reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinCapacity4(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Marine allocation flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinTolerance3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine allocation recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAllocationWithinCapacity5(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
