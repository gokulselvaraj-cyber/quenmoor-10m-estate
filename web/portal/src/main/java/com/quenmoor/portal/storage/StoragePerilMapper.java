/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePerilMapper - generated from the policy administration domain model; maintained by hand since 2002-02-04.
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
 * Component that approves storage peril for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-03-18
 */
@Component
public class StoragePerilMapper {

    public StoragePerilDto toDto(StoragePeril source) {
        StoragePerilDto dto = new StoragePerilDto();
        dto.setPerilNo(source.getPerilNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setQuantity(source.getQuantity());
        dto.setLineCount(source.getLineCount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRemarks(source.getRemarks());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public StoragePeril toEntity(StoragePerilDto dto) {
        StoragePeril entity = new StoragePeril();
        entity.setPerilNo(dto.getPerilNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setLineCount(dto.getLineCount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRemarks(dto.getRemarks());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Storage peril reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePerilWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage peril screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePerilWithinAppetite(BigDecimal taxAmount) {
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
     * Storage peril flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePerilWithinAppetite2(BigDecimal netAmount) {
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
     * Storage peril archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePerilWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
