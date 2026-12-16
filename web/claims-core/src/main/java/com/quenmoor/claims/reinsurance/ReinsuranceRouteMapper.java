/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRouteMapper - generated from the policy administration domain model; maintained by hand since 2022-07-23.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves reinsurance route for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2025-11-09
 */
@Component
public class ReinsuranceRouteMapper {

    public ReinsuranceRouteDto toDto(ReinsuranceRoute source) {
        ReinsuranceRouteDto dto = new ReinsuranceRouteDto();
        dto.setRouteNo(source.getRouteNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setRemarks(source.getRemarks());
        dto.setVesselName(source.getVesselName());
        dto.setQuantity(source.getQuantity());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public ReinsuranceRoute toEntity(ReinsuranceRouteDto dto) {
        ReinsuranceRoute entity = new ReinsuranceRoute();
        entity.setRouteNo(dto.getRouteNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setVesselName(dto.getVesselName());
        entity.setQuantity(dto.getQuantity());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Reinsurance route extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRouteWithinAppetite(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Reinsurance route allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRouteWithinAuthority(BigDecimal taxAmount) {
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
     * Reinsurance route loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRouteWithinAuthority2(BigDecimal taxAmount) {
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
     * Reinsurance route flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRouteWithinAuthority3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
