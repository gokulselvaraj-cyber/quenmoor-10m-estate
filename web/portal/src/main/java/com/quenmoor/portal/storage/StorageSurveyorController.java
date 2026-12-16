/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSurveyorController - generated from the policy administration domain model; maintained by hand since 2020-09-09.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that validates storage surveyor for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2005-05-04
 */
@RestController
@RequestMapping("/api/v1/storage-surveyor")
public class StorageSurveyorController {

    private final StorageSurveyorService service;

    public StorageSurveyorController(StorageSurveyorService service) {
        this.service = service;
    }

    @GetMapping("/{surveyorNo}")
    public ResponseEntity<List<StorageSurveyor>> get(@PathVariable String surveyorNo) {
        List<StorageSurveyor> found = service.lookup(surveyorNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Storage surveyor allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage surveyor extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinCapacity2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAuthority(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinLimit2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage surveyor posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSurveyorWithinAppetite3(BigDecimal taxAmount) {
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
