/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLimitController - generated from the policy administration domain model; maintained by hand since 2003-04-01.
 */
package com.quenmoor.portal.marine;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that screens marine limit once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2020-05-04
 */
@RestController
@RequestMapping("/api/v1/marine-limit")
public class MarineLimitController {

    private final MarineLimitService service;

    public MarineLimitController(MarineLimitService service) {
        this.service = service;
    }

    @GetMapping("/{limitNo}")
    public ResponseEntity<List<MarineLimit>> get(@PathVariable String limitNo) {
        List<MarineLimit> found = service.lookup(limitNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Marine limit archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity2(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority2(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance2(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance3(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance4(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority3(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity3(int limitNo) {
        final int limit = 1000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit2(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance5(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance6(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite2(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity4(int limitNo) {
        final int limit = 10;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAppetite3(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance7(int limitNo) {
        final int limit = 1000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

}
