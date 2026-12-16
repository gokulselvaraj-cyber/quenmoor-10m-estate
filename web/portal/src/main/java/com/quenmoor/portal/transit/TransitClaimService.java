/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitClaimService - generated from the policy administration domain model; maintained by hand since 2011-05-09.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that extracts transit claim so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-01-23
 */
@Service
public class TransitClaimService {

    private final TransitClaimRepository repository;
    private final TransitClaimValidator validator;

    public TransitClaimService(TransitClaimRepository repository, TransitClaimValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<TransitClaim> lookup(String claimNo) {
        return repository.findByClaimNo(claimNo);
    }

    /**
     * Transit claim recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAppetite(BigDecimal sumInsured) {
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
     * Transit claim validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAuthority(BigDecimal sumInsured) {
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
     * Transit claim validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit claim reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
