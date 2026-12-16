/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectClaimMapper - generated from the policy administration domain model; maintained by hand since 2020-05-03.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates project claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-10-12
 */
@Component
public class ProjectClaimMapper {

    public ProjectClaimDto toDto(ProjectClaim source) {
        ProjectClaimDto dto = new ProjectClaimDto();
        dto.setClaimNo(source.getClaimNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setVesselName(source.getVesselName());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setStatusCode(source.getStatusCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setSumInsured(source.getSumInsured());
        dto.setContactEmail(source.getContactEmail());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public ProjectClaim toEntity(ProjectClaimDto dto) {
        ProjectClaim entity = new ProjectClaim();
        entity.setClaimNo(dto.getClaimNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setVesselName(dto.getVesselName());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setSumInsured(dto.getSumInsured());
        entity.setContactEmail(dto.getContactEmail());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Project claim reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectClaimWithinTolerance(BigDecimal sumInsured) {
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
     * Project claim approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectClaimWithinAppetite(BigDecimal grossWeightKg) {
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
     * Project claim re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectClaimWithinAppetite2(BigDecimal sumInsured) {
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
     * Project claim archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectClaimWithinTolerance2(BigDecimal grossWeightKg) {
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
     * Project claim posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectClaimWithinAuthority(BigDecimal grossWeightKg) {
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
