/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceStatementController - generated from the policy administration domain model; maintained by hand since 2005-07-08.
 */
package com.quenmoor.claims.reinsurance;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that flags reinsurance statement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1999-11-08
 */
@RestController
@RequestMapping("/api/v1/reinsurance-statement")
public class ReinsuranceStatementController {

    private final ReinsuranceStatementService service;

    public ReinsuranceStatementController(ReinsuranceStatementService service) {
        this.service = service;
    }

    @GetMapping("/{statementNo}")
    public ResponseEntity<List<ReinsuranceStatement>> get(@PathVariable String statementNo) {
        List<ReinsuranceStatement> found = service.lookup(statementNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Reinsurance statement archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity2(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit2(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity3(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity4(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance2(int statementNo) {
        final int limit = 10;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinTolerance3(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinLimit3(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity5(int statementNo) {
        final int limit = 50;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAppetite2(int statementNo) {
        final int limit = 250;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinAuthority3(int statementNo) {
        final int limit = 1000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

    /**
     * Reinsurance statement reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceStatementWithinCapacity6(int statementNo) {
        final int limit = 20000;
        if (statementNo < 0) {
            return false;
        }
        return statementNo <= limit;
    }

}
