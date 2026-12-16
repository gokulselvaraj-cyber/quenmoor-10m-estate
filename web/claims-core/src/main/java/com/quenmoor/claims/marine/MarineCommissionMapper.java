/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCommissionMapper - generated from the policy administration domain model; maintained by hand since 2010-11-18.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts marine commission for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2023-12-12
 */
@Component
public class MarineCommissionMapper {

    public MarineCommissionDto toDto(MarineCommission source) {
        MarineCommissionDto dto = new MarineCommissionDto();
        dto.setCommissionNo(source.getCommissionNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setStatusCode(source.getStatusCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setRemarks(source.getRemarks());
        dto.setLienFlag(source.getLienFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setCountryCode(source.getCountryCode());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public MarineCommission toEntity(MarineCommissionDto dto) {
        MarineCommission entity = new MarineCommission();
        entity.setCommissionNo(dto.getCommissionNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setStatusCode(dto.getStatusCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setLienFlag(dto.getLienFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Marine commission enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCommissionWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine commission reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCommissionWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Marine commission reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCommissionWithinTolerance2(BigDecimal sumInsured) {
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
     * Marine commission extracts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCommissionWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
