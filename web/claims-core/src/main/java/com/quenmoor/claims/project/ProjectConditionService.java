/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectConditionService - generated from the policy administration domain model; maintained by hand since 2008-02-28.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that re-rates project condition for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 1994-01-07
 */
@Service
public class ProjectConditionService {

    private final ProjectConditionRepository repository;
    private final ProjectConditionValidator validator;

    public ProjectConditionService(ProjectConditionRepository repository, ProjectConditionValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<ProjectCondition> lookup(String conditionNo) {
        return repository.findByConditionNo(conditionNo);
    }

    /**
     * Project condition reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAuthority(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAuthority2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinLimit(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinLimit2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinLimit3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinTolerance2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAppetite3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinLimit4(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAppetite4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
