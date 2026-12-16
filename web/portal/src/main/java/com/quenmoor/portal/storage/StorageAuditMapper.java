/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageAuditMapper - generated from the policy administration domain model; maintained by hand since 2025-05-17.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles storage audit so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-03-08
 */
@Component
public class StorageAuditMapper {

    public StorageAuditDto toDto(StorageAudit source) {
        StorageAuditDto dto = new StorageAuditDto();
        dto.setAuditNo(source.getAuditNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCargoClass(source.getCargoClass());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setContactEmail(source.getContactEmail());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPerilCode(source.getPerilCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public StorageAudit toEntity(StorageAuditDto dto) {
        StorageAudit entity = new StorageAudit();
        entity.setAuditNo(dto.getAuditNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCargoClass(dto.getCargoClass());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPerilCode(dto.getPerilCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Storage audit re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage audit flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageAuditWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
