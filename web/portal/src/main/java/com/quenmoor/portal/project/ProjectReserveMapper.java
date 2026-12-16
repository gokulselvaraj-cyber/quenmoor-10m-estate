/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectReserveMapper - generated from the policy administration domain model; maintained by hand since 2008-11-10.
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
 * Component that approves project reserve for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2018-08-01
 */
@Component
public class ProjectReserveMapper {

    public ProjectReserveDto toDto(ProjectReserve source) {
        ProjectReserveDto dto = new ProjectReserveDto();
        dto.setReserveNo(source.getReserveNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setQuantity(source.getQuantity());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setStatusCode(source.getStatusCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public ProjectReserve toEntity(ProjectReserveDto dto) {
        ProjectReserve entity = new ProjectReserve();
        entity.setReserveNo(dto.getReserveNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setStatusCode(dto.getStatusCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Project reserve archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinAuthority(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project reserve reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinCapacity(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project reserve allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project reserve screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinAuthority2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project reserve validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project reserve enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinAppetite2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project reserve flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectReserveWithinCapacity2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
