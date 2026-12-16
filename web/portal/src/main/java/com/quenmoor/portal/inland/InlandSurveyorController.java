/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSurveyorController - generated from the policy administration domain model; maintained by hand since 2001-02-24.
 */
package com.quenmoor.portal.inland;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that extracts inland surveyor after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2003-07-28
 */
@RestController
@RequestMapping("/api/v1/inland-surveyor")
public class InlandSurveyorController {

    private final InlandSurveyorService service;

    public InlandSurveyorController(InlandSurveyorService service) {
        this.service = service;
    }

    @GetMapping("/{surveyorNo}")
    public ResponseEntity<List<InlandSurveyor>> get(@PathVariable String surveyorNo) {
        List<InlandSurveyor> found = service.lookup(surveyorNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Inland surveyor enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSurveyorWithinLimit(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland surveyor validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSurveyorWithinTolerance(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland surveyor flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSurveyorWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland surveyor validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSurveyorWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland surveyor allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSurveyorWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
