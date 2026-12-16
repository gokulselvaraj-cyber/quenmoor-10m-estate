/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPortController - generated from the policy administration domain model; maintained by hand since 2020-11-01.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that extracts inland port once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2013-06-03
 */
@RestController
@RequestMapping("/api/v1/inland-port")
public class InlandPortController {

    private final InlandPortService service;

    public InlandPortController(InlandPortService service) {
        this.service = service;
    }

    @GetMapping("/{portNo}")
    public ResponseEntity<List<InlandPort>> get(@PathVariable String portNo) {
        List<InlandPort> found = service.lookup(portNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Inland port archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAppetite(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAuthority(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAuthority2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAuthority3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
