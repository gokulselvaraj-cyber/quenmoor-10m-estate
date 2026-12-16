/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReferralController - generated from the policy administration domain model; maintained by hand since 2000-10-27.
 */
package com.quenmoor.portal.project;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that reverses project referral after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1994-08-06
 */
@RestController
@RequestMapping("/api/v1/project-referral")
public class ProjectReferralController {

    private final ProjectReferralService service;

    public ProjectReferralController(ProjectReferralService service) {
        this.service = service;
    }

    @GetMapping("/{referralNo}")
    public ResponseEntity<List<ProjectReferral>> get(@PathVariable String referralNo) {
        List<ProjectReferral> found = service.lookup(referralNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Project referral loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority(int referralNo) {
        final int limit = 250;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAuthority2(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinCapacity2(int referralNo) {
        final int limit = 20000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance2(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinLimit(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite2(int referralNo) {
        final int limit = 1000;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite3(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite4(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinAppetite5(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance3(int referralNo) {
        final int limit = 10;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

    /**
     * Project referral extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReferralWithinTolerance4(int referralNo) {
        final int limit = 50;
        if (referralNo < 0) {
            return false;
        }
        return referralNo <= limit;
    }

}
