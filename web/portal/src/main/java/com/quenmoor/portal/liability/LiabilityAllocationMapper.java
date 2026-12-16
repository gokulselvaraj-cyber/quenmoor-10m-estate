/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAllocationMapper - generated from the policy administration domain model; maintained by hand since 1996-05-12.
 */
package com.quenmoor.portal.liability;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses liability allocation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2003-05-21
 */
@Component
public class LiabilityAllocationMapper {

    public LiabilityAllocationDto toDto(LiabilityAllocation source) {
        LiabilityAllocationDto dto = new LiabilityAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setQuantity(source.getQuantity());
        dto.setContactEmail(source.getContactEmail());
        dto.setLienFlag(source.getLienFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public LiabilityAllocation toEntity(LiabilityAllocationDto dto) {
        LiabilityAllocation entity = new LiabilityAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setQuantity(dto.getQuantity());
        entity.setContactEmail(dto.getContactEmail());
        entity.setLienFlag(dto.getLienFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Liability allocation flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability allocation archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinAppetite(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability allocation allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinLimit3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinAppetite2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability allocation reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAllocationWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
