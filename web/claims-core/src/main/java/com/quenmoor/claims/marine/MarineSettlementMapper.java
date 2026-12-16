/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineSettlementMapper - generated from the policy administration domain model; maintained by hand since 2004-10-09.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads marine settlement after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2024-12-21
 */
@Component
public class MarineSettlementMapper {

    public MarineSettlementDto toDto(MarineSettlement source) {
        MarineSettlementDto dto = new MarineSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setContactEmail(source.getContactEmail());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setPerilCode(source.getPerilCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setLineCount(source.getLineCount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public MarineSettlement toEntity(MarineSettlementDto dto) {
        MarineSettlement entity = new MarineSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPerilCode(dto.getPerilCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLineCount(dto.getLineCount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Marine settlement reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine settlement approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine settlement screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinLimit(BigDecimal sumInsured) {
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
     * Marine settlement approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinAppetite(BigDecimal sumInsured) {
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
     * Marine settlement recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinLimit2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine settlement flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinCapacity2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine settlement re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSettlementWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
