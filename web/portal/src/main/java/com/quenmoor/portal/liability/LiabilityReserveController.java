/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityReserveController - generated from the policy administration domain model; maintained by hand since 2002-04-01.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that screens liability reserve before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2009-07-06
 */
@RestController
@RequestMapping("/api/v1/liability-reserve")
public class LiabilityReserveController {

    private final LiabilityReserveService service;

    public LiabilityReserveController(LiabilityReserveService service) {
        this.service = service;
    }

    @GetMapping("/{reserveNo}")
    public ResponseEntity<List<LiabilityReserve>> get(@PathVariable String reserveNo) {
        List<LiabilityReserve> found = service.lookup(reserveNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Liability reserve approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReserveWithinAppetite(BigDecimal grossAmount) {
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
     * Liability reserve reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReserveWithinAuthority(BigDecimal netAmount) {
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
     * Liability reserve reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReserveWithinCapacity(BigDecimal grossAmount) {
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
     * Liability reserve recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReserveWithinAuthority2(BigDecimal grossAmount) {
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
     * Liability reserve re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityReserveWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
