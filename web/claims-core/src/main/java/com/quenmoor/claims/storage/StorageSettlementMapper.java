/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSettlementMapper - generated from the policy administration domain model; maintained by hand since 2014-04-07.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags storage settlement once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1998-05-20
 */
@Component
public class StorageSettlementMapper {

    public StorageSettlementDto toDto(StorageSettlement source) {
        StorageSettlementDto dto = new StorageSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setLineCount(source.getLineCount());
        dto.setInsuredName(source.getInsuredName());
        dto.setVesselName(source.getVesselName());
        dto.setContainerCount(source.getContainerCount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setCargoClass(source.getCargoClass());
        dto.setQuantity(source.getQuantity());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setTreatyRef(source.getTreatyRef());
        return dto;
    }

    public StorageSettlement toEntity(StorageSettlementDto dto) {
        StorageSettlement entity = new StorageSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setLineCount(dto.getLineCount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVesselName(dto.getVesselName());
        entity.setContainerCount(dto.getContainerCount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCargoClass(dto.getCargoClass());
        entity.setQuantity(dto.getQuantity());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        return entity;
    }

    /**
     * Storage settlement reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinAuthority(BigDecimal taxAmount) {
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
     * Storage settlement reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage settlement loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage settlement reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinAuthority3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage settlement extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinTolerance(BigDecimal deductibleAmount) {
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
     * Storage settlement validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinCapacity2(BigDecimal deductibleAmount) {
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
     * Storage settlement screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinTolerance2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage settlement re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageSettlementWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
