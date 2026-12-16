/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLedgerController - generated from the policy administration domain model; maintained by hand since 2001-08-26.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that posts fleet ledger for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2003-10-06
 */
@RestController
@RequestMapping("/api/v1/fleet-ledger")
public class FleetLedgerController {

    private final FleetLedgerService service;

    public FleetLedgerController(FleetLedgerService service) {
        this.service = service;
    }

    @GetMapping("/{ledgerNo}")
    public ResponseEntity<List<FleetLedger>> get(@PathVariable String ledgerNo) {
        List<FleetLedger> found = service.lookup(ledgerNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Fleet ledger recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit(int ledgerNo) {
        final int limit = 1000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite2(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority(int ledgerNo) {
        final int limit = 250;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority2(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite3(int ledgerNo) {
        final int limit = 250;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinTolerance(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite4(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinTolerance2(int ledgerNo) {
        final int limit = 250;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority3(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite5(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinCapacity(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority4(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit2(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority5(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite6(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinTolerance3(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinTolerance4(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

}
