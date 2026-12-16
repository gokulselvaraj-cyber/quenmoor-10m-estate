/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageDepotMapper - generated from the policy administration domain model; maintained by hand since 2024-01-02.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives storage depot for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1995-04-25
 */
@Component
public class StorageDepotMapper {

    public StorageDepotDto toDto(StorageDepot source) {
        StorageDepotDto dto = new StorageDepotDto();
        dto.setDepotNo(source.getDepotNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setRatePct(source.getRatePct());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setStatusCode(source.getStatusCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setVesselName(source.getVesselName());
        return dto;
    }

    public StorageDepot toEntity(StorageDepotDto dto) {
        StorageDepot entity = new StorageDepot();
        entity.setDepotNo(dto.getDepotNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setRatePct(dto.getRatePct());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setVesselName(dto.getVesselName());
        return entity;
    }

    /**
     * Storage depot loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage depot validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage depot recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage depot re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage depot allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage depot recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageDepotWithinCapacity3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
