/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetJournalController - generated from the policy administration domain model; maintained by hand since 2022-03-06.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that posts fleet journal ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2004-11-19
 */
@RestController
@RequestMapping("/api/v1/fleet-journal")
public class FleetJournalController {

    private final FleetJournalService service;

    public FleetJournalController(FleetJournalService service) {
        this.service = service;
    }

    @GetMapping("/{journalNo}")
    public ResponseEntity<List<FleetJournal>> get(@PathVariable String journalNo) {
        List<FleetJournal> found = service.lookup(journalNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Fleet journal loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance2(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinTolerance3(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit(int journalNo) {
        final int limit = 20000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAppetite2(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinLimit2(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority(int journalNo) {
        final int limit = 1000;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinCapacity2(int journalNo) {
        final int limit = 50;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

    /**
     * Fleet journal validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetJournalWithinAuthority2(int journalNo) {
        final int limit = 10;
        if (journalNo < 0) {
            return false;
        }
        return journalNo <= limit;
    }

}
