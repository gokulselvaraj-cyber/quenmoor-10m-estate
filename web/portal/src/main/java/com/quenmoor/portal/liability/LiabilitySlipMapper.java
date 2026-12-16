/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySlipMapper - generated from the policy administration domain model; maintained by hand since 2021-05-22.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads liability slip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2007-05-17
 */
@Component
public class LiabilitySlipMapper {

    public LiabilitySlipDto toDto(LiabilitySlip source) {
        LiabilitySlipDto dto = new LiabilitySlipDto();
        dto.setSlipNo(source.getSlipNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRatePct(source.getRatePct());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setLienFlag(source.getLienFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setLineCount(source.getLineCount());
        dto.setInsuredName(source.getInsuredName());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public LiabilitySlip toEntity(LiabilitySlipDto dto) {
        LiabilitySlip entity = new LiabilitySlip();
        entity.setSlipNo(dto.getSlipNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRatePct(dto.getRatePct());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setLineCount(dto.getLineCount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Liability slip reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilitySlipWithinAppetite(BigDecimal taxAmount) {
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
     * Liability slip extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilitySlipWithinAppetite2(BigDecimal ratePct) {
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
     * Liability slip archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilitySlipWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
