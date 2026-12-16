/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExclusionService - generated from the policy administration domain model; maintained by hand since 2008-01-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that recalculates fleet exclusion for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1997-08-07
 */
@Service
public class FleetExclusionService {

    private final FleetExclusionRepository repository;
    private final FleetExclusionValidator validator;

    public FleetExclusionService(FleetExclusionRepository repository, FleetExclusionValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<FleetExclusion> lookup(String exclusionNo) {
        return repository.findByExclusionNo(exclusionNo);
    }

    /**
     * Fleet exclusion approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion extracts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite5(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
