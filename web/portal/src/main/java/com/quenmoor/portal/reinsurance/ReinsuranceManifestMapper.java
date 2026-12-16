/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceManifestMapper - generated from the policy administration domain model; maintained by hand since 1996-11-24.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens reinsurance manifest for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-08-21
 */
@Component
public class ReinsuranceManifestMapper {

    public ReinsuranceManifestDto toDto(ReinsuranceManifest source) {
        ReinsuranceManifestDto dto = new ReinsuranceManifestDto();
        dto.setManifestNo(source.getManifestNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        dto.setSumInsured(source.getSumInsured());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setVesselName(source.getVesselName());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public ReinsuranceManifest toEntity(ReinsuranceManifestDto dto) {
        ReinsuranceManifest entity = new ReinsuranceManifest();
        entity.setManifestNo(dto.getManifestNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        entity.setSumInsured(dto.getSumInsured());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Reinsurance manifest reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance manifest reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance manifest allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinAuthority(BigDecimal sumInsured) {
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
     * Reinsurance manifest approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance manifest approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinLimit(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance manifest allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceManifestWithinLimit2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
