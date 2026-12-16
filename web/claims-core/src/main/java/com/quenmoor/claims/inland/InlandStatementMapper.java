/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandStatementMapper - generated from the policy administration domain model; maintained by hand since 2004-12-25.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland statement once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-10-19
 */
@Component
public class InlandStatementMapper {

    public InlandStatementDto toDto(InlandStatement source) {
        InlandStatementDto dto = new InlandStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setLienFlag(source.getLienFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setQuantity(source.getQuantity());
        return dto;
    }

    public InlandStatement toEntity(InlandStatementDto dto) {
        InlandStatement entity = new InlandStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setLienFlag(dto.getLienFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setQuantity(dto.getQuantity());
        return entity;
    }

    /**
     * Inland statement loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland statement reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinAppetite2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland statement reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinLimit(BigDecimal deductibleAmount) {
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
     * Inland statement reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinAppetite3(BigDecimal deductibleAmount) {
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
     * Inland statement archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinCapacity(BigDecimal deductibleAmount) {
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
     * Inland statement extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinCapacity2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland statement archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinAppetite4(BigDecimal deductibleAmount) {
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
     * Inland statement allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinAppetite5(BigDecimal deductibleAmount) {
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
     * Inland statement flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandStatementWithinLimit2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
