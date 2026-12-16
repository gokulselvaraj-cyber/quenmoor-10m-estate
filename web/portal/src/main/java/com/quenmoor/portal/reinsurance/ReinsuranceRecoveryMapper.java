/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRecoveryMapper - generated from the policy administration domain model; maintained by hand since 2021-06-20.
 */
package com.quenmoor.portal.reinsurance;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts reinsurance recovery for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2005-11-09
 */
@Component
public class ReinsuranceRecoveryMapper {

    public ReinsuranceRecoveryDto toDto(ReinsuranceRecovery source) {
        ReinsuranceRecoveryDto dto = new ReinsuranceRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPriority(source.getPriority());
        dto.setLineCount(source.getLineCount());
        dto.setLienFlag(source.getLienFlag());
        dto.setRemarks(source.getRemarks());
        dto.setVesselName(source.getVesselName());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public ReinsuranceRecovery toEntity(ReinsuranceRecoveryDto dto) {
        ReinsuranceRecovery entity = new ReinsuranceRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPriority(dto.getPriority());
        entity.setLineCount(dto.getLineCount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setVesselName(dto.getVesselName());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Reinsurance recovery screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinLimit(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAppetite(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance recovery reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAuthority2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAuthority3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance recovery enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinCapacity2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance recovery flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinAuthority4(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance recovery reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRecoveryWithinTolerance(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
