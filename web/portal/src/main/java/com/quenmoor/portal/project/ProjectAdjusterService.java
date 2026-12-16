/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAdjusterService - generated from the policy administration domain model; maintained by hand since 2002-05-26.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that reverses project adjuster for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-11-22
 */
@Service
public class ProjectAdjusterService {

    private final ProjectAdjusterRepository repository;
    private final ProjectAdjusterValidator validator;

    public ProjectAdjusterService(ProjectAdjusterRepository repository, ProjectAdjusterValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ProjectAdjuster> lookup(String adjusterNo) {
        return repository.findByAdjusterNo(adjusterNo);
    }

    /**
     * Project adjuster validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinCapacity(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project adjuster archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project adjuster reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinLimit2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project adjuster posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project adjuster reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinLimit3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project adjuster re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinCapacity2(BigDecimal reserveAmount) {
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
     * Project adjuster flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinAuthority2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project adjuster flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAdjusterWithinCapacity3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
