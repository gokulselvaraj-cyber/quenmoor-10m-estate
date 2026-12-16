/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInspectionMapper - generated from the policy administration domain model; maintained by hand since 1996-02-20.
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
 * Component that reports on storage inspection for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2008-01-02
 */
@Component
public class StorageInspectionMapper {

    public StorageInspectionDto toDto(StorageInspection source) {
        StorageInspectionDto dto = new StorageInspectionDto();
        dto.setInspectionNo(source.getInspectionNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setVesselName(source.getVesselName());
        dto.setSumInsured(source.getSumInsured());
        dto.setRemarks(source.getRemarks());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCreatedTs(source.getCreatedTs());
        return dto;
    }

    public StorageInspection toEntity(StorageInspectionDto dto) {
        StorageInspection entity = new StorageInspection();
        entity.setInspectionNo(dto.getInspectionNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setVesselName(dto.getVesselName());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRemarks(dto.getRemarks());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCreatedTs(dto.getCreatedTs());
        return entity;
    }

    /**
     * Storage inspection approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInspectionWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage inspection recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInspectionWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Storage inspection archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInspectionWithinTolerance(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage inspection screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInspectionWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
