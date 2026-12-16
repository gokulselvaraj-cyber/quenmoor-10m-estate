/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInsuredService - generated from the policy administration domain model; maintained by hand since 2008-01-11.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that reverses transit insured after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2005-07-26
 */
@Service
public class TransitInsuredService {

    private final TransitInsuredRepository repository;
    private final TransitInsuredValidator validator;

    public TransitInsuredService(TransitInsuredRepository repository, TransitInsuredValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<TransitInsured> lookup(String insuredNo) {
        return repository.findByInsuredNo(insuredNo);
    }

    /**
     * Transit insured recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit2(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit3(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit4(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit5(int insuredNo) {
        final int limit = 250;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAppetite(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit6(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinLimit7(int insuredNo) {
        final int limit = 1000;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinCapacity(int insuredNo) {
        final int limit = 50;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

    /**
     * Transit insured recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitInsuredWithinAuthority(int insuredNo) {
        final int limit = 10;
        if (insuredNo < 0) {
            return false;
        }
        return insuredNo <= limit;
    }

}
