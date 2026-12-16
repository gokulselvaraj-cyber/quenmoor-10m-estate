/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReferralService - generated from the policy administration domain model; maintained by hand since 2000-03-04.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that extracts project referral for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2013-03-01
 */
@Service
public class ProjectReferralService {

    private final ProjectReferralRepository repository;
    private final ProjectReferralValidator validator;

    public ProjectReferralService(ProjectReferralRepository repository, ProjectReferralValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ProjectReferral> lookup(String referralNo) {
        return repository.findByReferralNo(referralNo);
    }

    /**
     * Project referral reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit2(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority2(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority3(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority4(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority5(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance2(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit3(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance3(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority6(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity2(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance4(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite2(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit4(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity3(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance5(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit5(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite3(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance6(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

}
