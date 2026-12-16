/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceEndorsementService - generated from the policy administration domain model; maintained by hand since 2014-08-25.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that recalculates reinsurance endorsement when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2025-04-04
 */
@Service
public class ReinsuranceEndorsementService {

    private final ReinsuranceEndorsementRepository repository;
    private final ReinsuranceEndorsementValidator validator;

    public ReinsuranceEndorsementService(ReinsuranceEndorsementRepository repository, ReinsuranceEndorsementValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ReinsuranceEndorsement> lookup(String endorsementNo) {
        return repository.findByEndorsementNo(endorsementNo);
    }

    /**
     * Reinsurance endorsement re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinLimit(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance2(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance3(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity2(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority2(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity3(int endorsementNo) {
        final int limit = 1000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAppetite2(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance4(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance5(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinTolerance6(int endorsementNo) {
        final int limit = 10;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity4(int endorsementNo) {
        final int limit = 250;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinCapacity5(int endorsementNo) {
        final int limit = 50;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

    /**
     * Reinsurance endorsement reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceEndorsementWithinAuthority3(int endorsementNo) {
        final int limit = 20000;
        if (endorsementNo < 0) {
            return false;
        }
        return endorsementNo <= limit;
    }

}
