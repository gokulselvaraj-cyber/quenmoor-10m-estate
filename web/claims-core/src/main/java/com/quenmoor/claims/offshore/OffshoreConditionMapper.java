/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreConditionMapper - generated from the policy administration domain model; maintained by hand since 2006-06-18.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles offshore condition so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-06-05
 */
@Component
public class OffshoreConditionMapper {

    public OffshoreConditionDto toDto(OffshoreCondition source) {
        OffshoreConditionDto dto = new OffshoreConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPriority(source.getPriority());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setContainerCount(source.getContainerCount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public OffshoreCondition toEntity(OffshoreConditionDto dto) {
        OffshoreCondition entity = new OffshoreCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPriority(dto.getPriority());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Offshore condition approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore condition approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore condition recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore condition recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore condition flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinLimit(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore condition reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinAppetite2(BigDecimal grossAmount) {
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
     * Offshore condition extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinTolerance2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore condition enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinTolerance3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore condition enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreConditionWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
