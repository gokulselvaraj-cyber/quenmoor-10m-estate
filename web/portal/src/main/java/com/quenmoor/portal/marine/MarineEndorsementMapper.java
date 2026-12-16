/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineEndorsementMapper - generated from the policy administration domain model; maintained by hand since 2011-08-21.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives marine endorsement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2000-07-16
 */
@Component
public class MarineEndorsementMapper {

    public MarineEndorsementDto toDto(MarineEndorsement source) {
        MarineEndorsementDto dto = new MarineEndorsementDto();
        dto.setEndorsementNo(source.getEndorsementNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setRatePct(source.getRatePct());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setLineCount(source.getLineCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setBrokerRef(source.getBrokerRef());
        return dto;
    }

    public MarineEndorsement toEntity(MarineEndorsementDto dto) {
        MarineEndorsement entity = new MarineEndorsement();
        entity.setEndorsementNo(dto.getEndorsementNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setRatePct(dto.getRatePct());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setLineCount(dto.getLineCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        return entity;
    }

    /**
     * Marine endorsement reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineEndorsementWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Marine endorsement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineEndorsementWithinTolerance(BigDecimal taxAmount) {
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
     * Marine endorsement reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineEndorsementWithinAppetite(BigDecimal taxAmount) {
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
     * Marine endorsement flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineEndorsementWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine endorsement approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineEndorsementWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
