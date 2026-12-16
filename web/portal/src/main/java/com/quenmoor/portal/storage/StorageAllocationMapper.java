/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageAllocationMapper - generated from the policy administration domain model; maintained by hand since 2013-04-09.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates storage allocation after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2025-08-08
 */
@Component
public class StorageAllocationMapper {

    public StorageAllocationDto toDto(StorageAllocation source) {
        StorageAllocationDto dto = new StorageAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setNetAmount(source.getNetAmount());
        dto.setRatePct(source.getRatePct());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public StorageAllocation toEntity(StorageAllocationDto dto) {
        StorageAllocation entity = new StorageAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRatePct(dto.getRatePct());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Storage allocation validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinTolerance(BigDecimal taxAmount) {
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
     * Storage allocation loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinLimit2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinAppetite(BigDecimal taxAmount) {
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
     * Storage allocation recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinLimit4(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinTolerance2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Storage allocation allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinAppetite2(BigDecimal ratePct) {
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
     * Storage allocation loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAllocationWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
