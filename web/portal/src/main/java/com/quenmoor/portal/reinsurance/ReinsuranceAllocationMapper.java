/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAllocationMapper - generated from the policy administration domain model; maintained by hand since 1998-08-13.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves reinsurance allocation for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-02-25
 */
@Component
public class ReinsuranceAllocationMapper {

    public ReinsuranceAllocationDto toDto(ReinsuranceAllocation source) {
        ReinsuranceAllocationDto dto = new ReinsuranceAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLineCount(source.getLineCount());
        dto.setPerilCode(source.getPerilCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setRemarks(source.getRemarks());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public ReinsuranceAllocation toEntity(ReinsuranceAllocationDto dto) {
        ReinsuranceAllocation entity = new ReinsuranceAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLineCount(dto.getLineCount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Reinsurance allocation screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinAuthority(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance allocation validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance allocation enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinTolerance(BigDecimal sumInsured) {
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
     * Reinsurance allocation re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinLimit(BigDecimal sumInsured) {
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
     * Reinsurance allocation flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinCapacity2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance allocation reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance allocation reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAllocationWithinTolerance2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
