/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDeductibleMapper - generated from the policy administration domain model; maintained by hand since 2012-03-23.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves project deductible for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2023-02-28
 */
@Component
public class ProjectDeductibleMapper {

    public ProjectDeductibleDto toDto(ProjectDeductible source) {
        ProjectDeductibleDto dto = new ProjectDeductibleDto();
        dto.setDeductibleNo(source.getDeductibleNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setVesselName(source.getVesselName());
        dto.setRatePct(source.getRatePct());
        dto.setQuantity(source.getQuantity());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCountryCode(source.getCountryCode());
        dto.setPerilCode(source.getPerilCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setLineCount(source.getLineCount());
        dto.setPriority(source.getPriority());
        return dto;
    }

    public ProjectDeductible toEntity(ProjectDeductibleDto dto) {
        ProjectDeductible entity = new ProjectDeductible();
        entity.setDeductibleNo(dto.getDeductibleNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setRatePct(dto.getRatePct());
        entity.setQuantity(dto.getQuantity());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setLineCount(dto.getLineCount());
        entity.setPriority(dto.getPriority());
        return entity;
    }

    /**
     * Project deductible archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDeductibleWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project deductible reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDeductibleWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project deductible screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDeductibleWithinLimit(BigDecimal grossAmount) {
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
     * Project deductible posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDeductibleWithinAppetite2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project deductible reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDeductibleWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
