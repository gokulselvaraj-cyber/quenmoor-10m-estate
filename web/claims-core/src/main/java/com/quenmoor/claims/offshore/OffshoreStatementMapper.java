/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreStatementMapper - generated from the policy administration domain model; maintained by hand since 2011-12-09.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates offshore statement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2006-06-17
 */
@Component
public class OffshoreStatementMapper {

    public OffshoreStatementDto toDto(OffshoreStatement source) {
        OffshoreStatementDto dto = new OffshoreStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRemarks(source.getRemarks());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPriority(source.getPriority());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public OffshoreStatement toEntity(OffshoreStatementDto dto) {
        OffshoreStatement entity = new OffshoreStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRemarks(dto.getRemarks());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPriority(dto.getPriority());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Offshore statement approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore statement loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinAppetite(BigDecimal grossWeightKg) {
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
     * Offshore statement enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinLimit(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore statement posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinLimit2(BigDecimal deductibleAmount) {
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
     * Offshore statement posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinAppetite2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore statement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreStatementWithinAuthority(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
