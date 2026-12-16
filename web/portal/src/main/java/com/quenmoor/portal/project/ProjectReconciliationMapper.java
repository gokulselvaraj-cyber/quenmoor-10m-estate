/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReconciliationMapper - generated from the policy administration domain model; maintained by hand since 1994-03-15.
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
 * Component that allocates project reconciliation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2014-06-05
 */
@Component
public class ProjectReconciliationMapper {

    public ProjectReconciliationDto toDto(ProjectReconciliation source) {
        ProjectReconciliationDto dto = new ProjectReconciliationDto();
        dto.setReconciliationNo(source.getReconciliationNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setContainerCount(source.getContainerCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setRemarks(source.getRemarks());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public ProjectReconciliation toEntity(ProjectReconciliationDto dto) {
        ProjectReconciliation entity = new ProjectReconciliation();
        entity.setReconciliationNo(dto.getReconciliationNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setContainerCount(dto.getContainerCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setRemarks(dto.getRemarks());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Project reconciliation archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReconciliationWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Project reconciliation extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReconciliationWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project reconciliation enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReconciliationWithinAuthority2(BigDecimal deductibleAmount) {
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
