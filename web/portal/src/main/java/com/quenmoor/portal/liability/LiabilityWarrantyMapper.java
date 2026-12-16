/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityWarrantyMapper - generated from the policy administration domain model; maintained by hand since 1998-04-13.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates liability warranty for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2004-06-10
 */
@Component
public class LiabilityWarrantyMapper {

    public LiabilityWarrantyDto toDto(LiabilityWarranty source) {
        LiabilityWarrantyDto dto = new LiabilityWarrantyDto();
        dto.setWarrantyNo(source.getWarrantyNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setStatusCode(source.getStatusCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public LiabilityWarranty toEntity(LiabilityWarrantyDto dto) {
        LiabilityWarranty entity = new LiabilityWarranty();
        entity.setWarrantyNo(dto.getWarrantyNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setStatusCode(dto.getStatusCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Liability warranty screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinTolerance(BigDecimal grossWeightKg) {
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
     * Liability warranty validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinAuthority(BigDecimal deductibleAmount) {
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
     * Liability warranty approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinCapacity(BigDecimal deductibleAmount) {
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
     * Liability warranty extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinLimit(BigDecimal reserveAmount) {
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
     * Liability warranty recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinTolerance2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Liability warranty reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinAppetite(BigDecimal grossWeightKg) {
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
     * Liability warranty reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityWarrantyWithinCapacity2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
