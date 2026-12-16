/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetExclusionMapper - generated from the policy administration domain model; maintained by hand since 2017-05-15.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet exclusion for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2000-07-25
 */
@Component
public class FleetExclusionMapper {

    public FleetExclusionDto toDto(FleetExclusion source) {
        FleetExclusionDto dto = new FleetExclusionDto();
        dto.setExclusionNo(source.getExclusionNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setStatusCode(source.getStatusCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVesselName(source.getVesselName());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setLineCount(source.getLineCount());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public FleetExclusion toEntity(FleetExclusionDto dto) {
        FleetExclusion entity = new FleetExclusion();
        entity.setExclusionNo(dto.getExclusionNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setStatusCode(dto.getStatusCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVesselName(dto.getVesselName());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setLineCount(dto.getLineCount());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Fleet exclusion validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAuthority(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAuthority2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity5(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity6(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet exclusion reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinLimit5(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinAuthority3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet exclusion reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinCapacity7(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet exclusion allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetExclusionWithinTolerance3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
