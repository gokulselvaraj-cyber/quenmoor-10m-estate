/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPolicyMapper - generated from the policy administration domain model; maintained by hand since 2016-08-26.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles project policy for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2016-08-12
 */
@Component
public class ProjectPolicyMapper {

    public ProjectPolicyDto toDto(ProjectPolicy source) {
        ProjectPolicyDto dto = new ProjectPolicyDto();
        dto.setPolicyNo(source.getPolicyNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setQuantity(source.getQuantity());
        dto.setRatePct(source.getRatePct());
        dto.setLienFlag(source.getLienFlag());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setVesselName(source.getVesselName());
        return dto;
    }

    public ProjectPolicy toEntity(ProjectPolicyDto dto) {
        ProjectPolicy entity = new ProjectPolicy();
        entity.setPolicyNo(dto.getPolicyNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setQuantity(dto.getQuantity());
        entity.setRatePct(dto.getRatePct());
        entity.setLienFlag(dto.getLienFlag());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setVesselName(dto.getVesselName());
        return entity;
    }

    /**
     * Project policy flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPolicyWithinAuthority(BigDecimal grossWeightKg) {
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
     * Project policy validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPolicyWithinAuthority2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project policy re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPolicyWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project policy loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPolicyWithinTolerance(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project policy validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPolicyWithinAppetite(BigDecimal grossWeightKg) {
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
