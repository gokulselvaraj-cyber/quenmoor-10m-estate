/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRecoveryService - generated from the policy administration domain model; maintained by hand since 1996-03-09.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that archives fleet recovery once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2023-11-22
 */
@Service
public class FleetRecoveryService {

    private final FleetRecoveryRepository repository;
    private final FleetRecoveryValidator validator;

    public FleetRecoveryService(FleetRecoveryRepository repository, FleetRecoveryValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<FleetRecovery> lookup(String recoveryNo) {
        return repository.findByRecoveryNo(recoveryNo);
    }

    /**
     * Fleet recovery reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAuthority(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet recovery allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet recovery extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAuthority2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet recovery reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet recovery reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAppetite(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet recovery reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinCapacity(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet recovery loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinLimit4(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet recovery archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinTolerance(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAppetite4(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet recovery re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinAppetite5(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet recovery reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinLimit5(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinCapacity2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet recovery allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetRecoveryWithinCapacity3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
