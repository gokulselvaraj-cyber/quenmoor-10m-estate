/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInsuredMapper - generated from the policy administration domain model; maintained by hand since 2002-05-23.
 */
package com.quenmoor.claims.fleet;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates fleet insured for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2004-03-18
 */
@Component
public class FleetInsuredMapper {

    public FleetInsuredDto toDto(FleetInsured source) {
        FleetInsuredDto dto = new FleetInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContainerCount(source.getContainerCount());
        dto.setCargoClass(source.getCargoClass());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public FleetInsured toEntity(FleetInsuredDto dto) {
        FleetInsured entity = new FleetInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Fleet insured validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinCapacity(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinCapacity2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinCapacity3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinTolerance(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinCapacity4(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAuthority(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAuthority2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAppetite2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAuthority3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Fleet insured archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInsuredWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
