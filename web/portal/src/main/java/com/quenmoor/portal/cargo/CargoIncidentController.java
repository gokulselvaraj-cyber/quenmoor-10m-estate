/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoIncidentController - generated from the policy administration domain model; maintained by hand since 2004-12-19.
 */
package com.quenmoor.portal.cargo;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that posts cargo incident so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2014-11-14
 */
@RestController
@RequestMapping("/api/v1/cargo-incident")
public class CargoIncidentController {

    private final CargoIncidentService service;

    public CargoIncidentController(CargoIncidentService service) {
        this.service = service;
    }

    @GetMapping("/{incidentNo}")
    public ResponseEntity<List<CargoIncident>> get(@PathVariable String incidentNo) {
        List<CargoIncident> found = service.lookup(incidentNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Cargo incident flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinTolerance(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinTolerance2(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity2(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority2(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit2(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinTolerance3(int incidentNo) {
        final int limit = 10;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

}
