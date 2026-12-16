/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitDocumentMapper - generated from the policy administration domain model; maintained by hand since 2016-04-04.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles transit document once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2015-07-03
 */
@Component
public class TransitDocumentMapper {

    public TransitDocumentDto toDto(TransitDocument source) {
        TransitDocumentDto dto = new TransitDocumentDto();
        dto.setDocumentNo(source.getDocumentNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setPerilCode(source.getPerilCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setQuantity(source.getQuantity());
        dto.setLineCount(source.getLineCount());
        dto.setVesselName(source.getVesselName());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setSumInsured(source.getSumInsured());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public TransitDocument toEntity(TransitDocumentDto dto) {
        TransitDocument entity = new TransitDocument();
        entity.setDocumentNo(dto.getDocumentNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setQuantity(dto.getQuantity());
        entity.setLineCount(dto.getLineCount());
        entity.setVesselName(dto.getVesselName());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setSumInsured(dto.getSumInsured());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Transit document reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinCapacity(BigDecimal deductibleAmount) {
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
     * Transit document approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinAuthority(BigDecimal deductibleAmount) {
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
     * Transit document reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit document posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinCapacity3(BigDecimal sumInsured) {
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
     * Transit document reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinAuthority2(BigDecimal taxAmount) {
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
     * Transit document reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinAuthority3(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Transit document recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinCapacity4(BigDecimal sumInsured) {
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
     * Transit document posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinAuthority4(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit document screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitDocumentWithinAuthority5(BigDecimal grossWeightKg) {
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
