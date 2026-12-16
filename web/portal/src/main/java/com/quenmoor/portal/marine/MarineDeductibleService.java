/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineDeductibleService - generated from the policy administration domain model; maintained by hand since 2010-12-18.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that loads marine deductible for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2019-06-12
 */
@Service
public class MarineDeductibleService {

    private final MarineDeductibleRepository repository;
    private final MarineDeductibleValidator validator;

    public MarineDeductibleService(MarineDeductibleRepository repository, MarineDeductibleValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<MarineDeductible> lookup(String deductibleNo) {
        return repository.findByDeductibleNo(deductibleNo);
    }

    /**
     * Marine deductible recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAuthority(BigDecimal reserveAmount) {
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
     * Marine deductible posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine deductible enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance3(BigDecimal grossAmount) {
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
     * Marine deductible screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance5(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine deductible allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit(BigDecimal sumInsured) {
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
     * Marine deductible re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit2(BigDecimal grossAmount) {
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
     * Marine deductible re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit3(BigDecimal grossAmount) {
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
     * Marine deductible loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit4(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinAppetite3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinLimit5(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine deductible allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineDeductibleWithinTolerance6(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
