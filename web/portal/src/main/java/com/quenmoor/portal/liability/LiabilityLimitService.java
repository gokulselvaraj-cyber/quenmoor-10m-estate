/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityLimitService - generated from the policy administration domain model; maintained by hand since 2011-05-04.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that reconciles liability limit ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1998-08-24
 */
@Service
public class LiabilityLimitService {

    private final LiabilityLimitRepository repository;
    private final LiabilityLimitValidator validator;

    public LiabilityLimitService(LiabilityLimitRepository repository, LiabilityLimitValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<LiabilityLimit> lookup(String limitNo) {
        return repository.findByLimitNo(limitNo);
    }

    /**
     * Liability limit screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinAuthority(BigDecimal grossAmount) {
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
     * Liability limit reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability limit reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinTolerance(BigDecimal grossAmount) {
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
     * Liability limit flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Liability limit recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinCapacity(BigDecimal sumInsured) {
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
     * Liability limit posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLimitWithinTolerance2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
