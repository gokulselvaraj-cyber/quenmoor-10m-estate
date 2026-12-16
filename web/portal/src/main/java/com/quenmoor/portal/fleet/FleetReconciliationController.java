/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliationController - generated from the policy administration domain model; maintained by hand since 2013-11-24.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that re-rates fleet reconciliation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1995-02-25
 */
@RestController
@RequestMapping("/api/v1/fleet-reconciliation")
public class FleetReconciliationController {

    private final FleetReconciliationService service;

    public FleetReconciliationController(FleetReconciliationService service) {
        this.service = service;
    }

    @GetMapping("/{reconciliationNo}")
    public ResponseEntity<List<FleetReconciliation>> get(@PathVariable String reconciliationNo) {
        List<FleetReconciliation> found = service.lookup(reconciliationNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Fleet reconciliation recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance2(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity2(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite2(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance3(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority3(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit2(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity3(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit3(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance4(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAuthority4(int reconciliationNo) {
        final int limit = 250;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

}
