/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRecoveryController - generated from the policy administration domain model; maintained by hand since 2013-10-06.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that reconciles project recovery for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2018-03-16
 */
@RestController
@RequestMapping("/api/v1/project-recovery")
public class ProjectRecoveryController {

    private final ProjectRecoveryService service;

    public ProjectRecoveryController(ProjectRecoveryService service) {
        this.service = service;
    }

    @GetMapping("/{recoveryNo}")
    public ResponseEntity<List<ProjectRecovery>> get(@PathVariable String recoveryNo) {
        List<ProjectRecovery> found = service.lookup(recoveryNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Project recovery loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite3(BigDecimal reserveAmount) {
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
     * Project recovery archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit4(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAuthority2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite5(BigDecimal reserveAmount) {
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
     * Project recovery approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite6(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit5(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity4(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite7(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite8(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance5(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite9(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity5(BigDecimal grossAmount) {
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
