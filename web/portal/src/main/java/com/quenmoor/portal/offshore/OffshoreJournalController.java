/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreJournalController - generated from the policy administration domain model; maintained by hand since 2019-09-06.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that extracts offshore journal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2012-09-02
 */
@RestController
@RequestMapping("/api/v1/offshore-journal")
public class OffshoreJournalController {

    private final OffshoreJournalService service;

    public OffshoreJournalController(OffshoreJournalService service) {
        this.service = service;
    }

    @GetMapping("/{journalNo}")
    public ResponseEntity<List<OffshoreJournal>> get(@PathVariable String journalNo) {
        List<OffshoreJournal> found = service.lookup(journalNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Offshore journal archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAuthority(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore journal loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinLimit(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore journal reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore journal loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinCapacity2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore journal allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite5(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAuthority3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinLimit2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore journal enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinCapacity3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAuthority4(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore journal posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinTolerance3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
