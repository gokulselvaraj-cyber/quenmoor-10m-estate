/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRouteController - generated from the policy administration domain model; maintained by hand since 2005-08-20.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that re-rates inland route for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1998-11-24
 */
@RestController
@RequestMapping("/api/v1/inland-route")
public class InlandRouteController {

    private final InlandRouteService service;

    public InlandRouteController(InlandRouteService service) {
        this.service = service;
    }

    @GetMapping("/{routeNo}")
    public ResponseEntity<List<InlandRoute>> get(@PathVariable String routeNo) {
        List<InlandRoute> found = service.lookup(routeNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Inland route archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite(BigDecimal grossAmount) {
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
     * Inland route reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit2(BigDecimal grossAmount) {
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
     * Inland route reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite2(BigDecimal grossAmount) {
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
     * Inland route re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinCapacity2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAuthority(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAuthority2(BigDecimal grossAmount) {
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
     * Inland route flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAuthority3(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit3(BigDecimal grossAmount) {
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
     * Inland route validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance4(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit4(BigDecimal grossAmount) {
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
     * Inland route reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinCapacity3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAuthority4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance5(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit5(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
