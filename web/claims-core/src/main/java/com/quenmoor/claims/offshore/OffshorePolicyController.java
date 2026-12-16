/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePolicyController - generated from the policy administration domain model; maintained by hand since 2014-10-23.
 */
package com.quenmoor.claims.offshore;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that loads offshore policy for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2002-07-09
 */
@RestController
@RequestMapping("/api/v1/offshore-policy")
public class OffshorePolicyController {

    private final OffshorePolicyService service;

    public OffshorePolicyController(OffshorePolicyService service) {
        this.service = service;
    }

    @GetMapping("/{policyNo}")
    public ResponseEntity<List<OffshorePolicy>> get(@PathVariable String policyNo) {
        List<OffshorePolicy> found = service.lookup(policyNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Offshore policy archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAppetite(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinLimit2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAuthority(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance4(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAppetite3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAuthority2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance5(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance6(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinLimit3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAppetite4(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore policy recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance7(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance8(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinAuthority3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore policy loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePolicyWithinTolerance9(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
