/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRateMapper - generated from the policy administration domain model; maintained by hand since 2006-03-04.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates reinsurance rate when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2005-03-21
 */
@Component
public class ReinsuranceRateMapper {

    public ReinsuranceRateDto toDto(ReinsuranceRate source) {
        ReinsuranceRateDto dto = new ReinsuranceRateDto();
        dto.setRateNo(source.getRateNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPerilCode(source.getPerilCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCreatedBy(source.getCreatedBy());
        return dto;
    }

    public ReinsuranceRate toEntity(ReinsuranceRateDto dto) {
        ReinsuranceRate entity = new ReinsuranceRate();
        entity.setRateNo(dto.getRateNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        return entity;
    }

    /**
     * Reinsurance rate recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinTolerance(BigDecimal sumInsured) {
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
     * Reinsurance rate flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinCapacity(BigDecimal sumInsured) {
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
     * Reinsurance rate archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinLimit(BigDecimal grossAmount) {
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
     * Reinsurance rate reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinAuthority(BigDecimal sumInsured) {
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
     * Reinsurance rate reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinLimit2(BigDecimal grossAmount) {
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
     * Reinsurance rate screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinAuthority2(BigDecimal sumInsured) {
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
     * Reinsurance rate approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinTolerance2(BigDecimal grossAmount) {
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
     * Reinsurance rate screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRateWithinAuthority3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
