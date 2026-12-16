/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitVoyageController - generated from the policy administration domain model; maintained by hand since 2009-05-10.
 */
package com.quenmoor.claims.transit;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that posts transit voyage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2005-06-04
 */
@RestController
@RequestMapping("/api/v1/transit-voyage")
public class TransitVoyageController {

    private final TransitVoyageService service;

    public TransitVoyageController(TransitVoyageService service) {
        this.service = service;
    }

    @GetMapping("/{voyageNo}")
    public ResponseEntity<List<TransitVoyage>> get(@PathVariable String voyageNo) {
        List<TransitVoyage> found = service.lookup(voyageNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Transit voyage enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAuthority(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAuthority2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAuthority3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAppetite(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAuthority4(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinCapacity2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinAuthority5(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit voyage reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitVoyageWithinTolerance2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
