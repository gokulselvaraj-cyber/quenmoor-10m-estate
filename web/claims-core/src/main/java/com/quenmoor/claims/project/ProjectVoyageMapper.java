/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectVoyageMapper - generated from the policy administration domain model; maintained by hand since 2016-02-09.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles project voyage for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2001-11-02
 */
@Component
public class ProjectVoyageMapper {

    public ProjectVoyageDto toDto(ProjectVoyage source) {
        ProjectVoyageDto dto = new ProjectVoyageDto();
        dto.setVoyageNo(source.getVoyageNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setLineCount(source.getLineCount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setPerilCode(source.getPerilCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVesselName(source.getVesselName());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public ProjectVoyage toEntity(ProjectVoyageDto dto) {
        ProjectVoyage entity = new ProjectVoyage();
        entity.setVoyageNo(dto.getVoyageNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setLineCount(dto.getLineCount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setPerilCode(dto.getPerilCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Project voyage screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinAuthority(BigDecimal grossAmount) {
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
     * Project voyage reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinTolerance(BigDecimal grossAmount) {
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
     * Project voyage reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project voyage flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinLimit(BigDecimal sumInsured) {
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
     * Project voyage approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project voyage validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project voyage re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinAuthority2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project voyage screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectVoyageWithinTolerance2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
