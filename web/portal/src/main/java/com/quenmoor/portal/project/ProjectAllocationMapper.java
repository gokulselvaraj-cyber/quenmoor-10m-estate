/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAllocationMapper - generated from the policy administration domain model; maintained by hand since 2014-08-20.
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
 * Component that flags project allocation ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2000-09-08
 */
@Component
public class ProjectAllocationMapper {

    public ProjectAllocationDto toDto(ProjectAllocation source) {
        ProjectAllocationDto dto = new ProjectAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setLienFlag(source.getLienFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setContactEmail(source.getContactEmail());
        dto.setLineCount(source.getLineCount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public ProjectAllocation toEntity(ProjectAllocationDto dto) {
        ProjectAllocation entity = new ProjectAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setLienFlag(dto.getLienFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setContactEmail(dto.getContactEmail());
        entity.setLineCount(dto.getLineCount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Project allocation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project allocation posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project allocation reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinCapacity(BigDecimal deductibleAmount) {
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
     * Project allocation reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project allocation posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinLimit2(BigDecimal reserveAmount) {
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
     * Project allocation flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinTolerance2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project allocation reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAllocationWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
