/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCurrencyMapper - generated from the policy administration domain model; maintained by hand since 2022-12-27.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves reinsurance currency when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2022-01-12
 */
@Component
public class ReinsuranceCurrencyMapper {

    public ReinsuranceCurrencyDto toDto(ReinsuranceCurrency source) {
        ReinsuranceCurrencyDto dto = new ReinsuranceCurrencyDto();
        dto.setCurrencyNo(source.getCurrencyNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPriority(source.getPriority());
        dto.setInsuredName(source.getInsuredName());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setLineCount(source.getLineCount());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public ReinsuranceCurrency toEntity(ReinsuranceCurrencyDto dto) {
        ReinsuranceCurrency entity = new ReinsuranceCurrency();
        entity.setCurrencyNo(dto.getCurrencyNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPriority(dto.getPriority());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setLineCount(dto.getLineCount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Reinsurance currency reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance currency reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinAuthority(BigDecimal grossWeightKg) {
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
     * Reinsurance currency validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinCapacity(BigDecimal grossWeightKg) {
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
     * Reinsurance currency validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinAppetite2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance currency enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance currency approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCurrencyWithinTolerance(BigDecimal grossWeightKg) {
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
