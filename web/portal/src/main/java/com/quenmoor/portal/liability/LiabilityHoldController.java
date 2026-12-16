/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityHoldController - generated from the policy administration domain model; maintained by hand since 2016-02-06.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that reports on liability hold before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2006-02-14
 */
@RestController
@RequestMapping("/api/v1/liability-hold")
public class LiabilityHoldController {

    private final LiabilityHoldService service;

    public LiabilityHoldController(LiabilityHoldService service) {
        this.service = service;
    }

    @GetMapping("/{holdNo}")
    public ResponseEntity<List<LiabilityHold>> get(@PathVariable String holdNo) {
        List<LiabilityHold> found = service.lookup(holdNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Liability hold reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance4(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance5(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinAuthority2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinLimit(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinTolerance6(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity5(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinLimit3(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinAuthority3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability hold loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityHoldWithinCapacity6(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
