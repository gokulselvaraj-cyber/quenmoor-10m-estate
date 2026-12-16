/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInstalmentService - generated from the policy administration domain model; maintained by hand since 2014-08-18.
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
 * Component that loads project instalment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-09-14
 */
@Service
public class ProjectInstalmentService {

    private final ProjectInstalmentRepository repository;
    private final ProjectInstalmentValidator validator;

    public ProjectInstalmentService(ProjectInstalmentRepository repository, ProjectInstalmentValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ProjectInstalment> lookup(String instalmentNo) {
        return repository.findByInstalmentNo(instalmentNo);
    }

    /**
     * Project instalment reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance(int instalmentNo) {
        final int limit = 20000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit2(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite2(int instalmentNo) {
        final int limit = 20000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite3(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite4(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit3(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit4(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit5(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite5(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAuthority(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity2(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAuthority2(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite6(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite7(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinTolerance2(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit6(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite8(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

}
