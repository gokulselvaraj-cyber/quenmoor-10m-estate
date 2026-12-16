/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoIncidentService - generated from the policy administration domain model; maintained by hand since 1997-11-08.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that allocates cargo incident when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2025-11-13
 */
@Service
public class CargoIncidentService {

    private final CargoIncidentRepository repository;
    private final CargoIncidentValidator validator;

    public CargoIncidentService(CargoIncidentRepository repository, CargoIncidentValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<CargoIncident> lookup(String incidentNo) {
        return repository.findByIncidentNo(incidentNo);
    }

    /**
     * Cargo incident recalculates when the vessel changes flag.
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
     * Cargo incident re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident posts for the quarter-end accrual.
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
     * Cargo incident loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit2(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident screens when the vessel changes flag.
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
     * Cargo incident extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit3(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity2(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity3(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity4(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity5(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit4(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority2(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit5(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit6(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite2(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinCapacity6(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite3(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

}
