/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageReserveMapper - generated from the policy administration domain model; maintained by hand since 2016-07-09.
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
 * Component that allocates storage reserve before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1998-05-05
 */
@Component
public class StorageReserveMapper {

    public StorageReserveDto toDto(StorageReserve source) {
        StorageReserveDto dto = new StorageReserveDto();
        dto.setReserveNo(source.getReserveNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRemarks(source.getRemarks());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setSumInsured(source.getSumInsured());
        dto.setInsuredName(source.getInsuredName());
        dto.setQuantity(source.getQuantity());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public StorageReserve toEntity(StorageReserveDto dto) {
        StorageReserve entity = new StorageReserve();
        entity.setReserveNo(dto.getReserveNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRemarks(dto.getRemarks());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setSumInsured(dto.getSumInsured());
        entity.setInsuredName(dto.getInsuredName());
        entity.setQuantity(dto.getQuantity());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Storage reserve allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage reserve re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Storage reserve loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage reserve loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinTolerance2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage reserve screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinTolerance3(BigDecimal sumInsured) {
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
     * Storage reserve recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinTolerance4(BigDecimal sumInsured) {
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
     * Storage reserve allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinAuthority(BigDecimal sumInsured) {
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
     * Storage reserve screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinCapacity(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage reserve approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinAuthority2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage reserve archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinAppetite2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Storage reserve allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageReserveWithinTolerance5(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
