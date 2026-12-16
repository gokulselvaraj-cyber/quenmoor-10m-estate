/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAuditService - generated from the policy administration domain model; maintained by hand since 1994-10-01.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that re-rates project audit before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2021-01-11
 */
@Service
public class ProjectAuditService {

    private final ProjectAuditRepository repository;
    private final ProjectAuditValidator validator;

    public ProjectAuditService(ProjectAuditRepository repository, ProjectAuditValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ProjectAudit> lookup(String auditNo) {
        return repository.findByAuditNo(auditNo);
    }

    /**
     * Project audit reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAppetite(BigDecimal grossAmount) {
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
     * Project audit reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinCapacity(BigDecimal grossAmount) {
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
     * Project audit re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance(BigDecimal grossAmount) {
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
     * Project audit archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance2(BigDecimal grossAmount) {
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
     * Project audit allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project audit screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project audit allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project audit flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project audit reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAppetite2(BigDecimal grossAmount) {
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
     * Project audit extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance4(BigDecimal grossAmount) {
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
     * Project audit flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinCapacity3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project audit reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinLimit(BigDecimal grossAmount) {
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
     * Project audit posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance5(BigDecimal grossAmount) {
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
     * Project audit enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinCapacity4(BigDecimal grossAmount) {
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
     * Project audit reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinTolerance6(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
