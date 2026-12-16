/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSettlementMapper - generated from the policy administration domain model; maintained by hand since 2021-05-14.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on project settlement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2011-10-10
 */
@Component
public class ProjectSettlementMapper {

    public ProjectSettlementDto toDto(ProjectSettlement source) {
        ProjectSettlementDto dto = new ProjectSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public ProjectSettlement toEntity(ProjectSettlementDto dto) {
        ProjectSettlement entity = new ProjectSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Project settlement loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinAuthority(BigDecimal sumInsured) {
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
     * Project settlement posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project settlement screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinAuthority2(BigDecimal deductibleAmount) {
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
     * Project settlement allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinLimit(BigDecimal deductibleAmount) {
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
     * Project settlement posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinLimit2(BigDecimal grossWeightKg) {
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
     * Project settlement reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinTolerance(BigDecimal deductibleAmount) {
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
     * Project settlement validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectSettlementWithinAuthority3(BigDecimal deductibleAmount) {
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
