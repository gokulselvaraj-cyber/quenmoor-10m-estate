/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExclusionMapper - generated from the policy administration domain model; maintained by hand since 2015-05-07.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads marine exclusion when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2024-07-22
 */
@Component
public class MarineExclusionMapper {

    public MarineExclusionDto toDto(MarineExclusion source) {
        MarineExclusionDto dto = new MarineExclusionDto();
        dto.setExclusionNo(source.getExclusionNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setLienFlag(source.getLienFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setVesselName(source.getVesselName());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public MarineExclusion toEntity(MarineExclusionDto dto) {
        MarineExclusion entity = new MarineExclusion();
        entity.setExclusionNo(dto.getExclusionNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setLienFlag(dto.getLienFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setVesselName(dto.getVesselName());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Marine exclusion re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinAuthority(BigDecimal sumInsured) {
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
     * Marine exclusion extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine exclusion extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinCapacity(BigDecimal grossAmount) {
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
     * Marine exclusion validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinAuthority3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine exclusion reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Marine exclusion reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinCapacity2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Marine exclusion flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinCapacity3(BigDecimal deductibleAmount) {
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
     * Marine exclusion validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinLimit2(BigDecimal deductibleAmount) {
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
     * Marine exclusion validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineExclusionWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
