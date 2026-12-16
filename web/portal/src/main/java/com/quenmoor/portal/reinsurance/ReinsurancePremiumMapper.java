/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePremiumMapper - generated from the policy administration domain model; maintained by hand since 2023-03-05.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens reinsurance premium before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2025-09-18
 */
@Component
public class ReinsurancePremiumMapper {

    public ReinsurancePremiumDto toDto(ReinsurancePremium source) {
        ReinsurancePremiumDto dto = new ReinsurancePremiumDto();
        dto.setPremiumNo(source.getPremiumNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setCountryCode(source.getCountryCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public ReinsurancePremium toEntity(ReinsurancePremiumDto dto) {
        ReinsurancePremium entity = new ReinsurancePremium();
        entity.setPremiumNo(dto.getPremiumNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCountryCode(dto.getCountryCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Reinsurance premium posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePremiumWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance premium posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePremiumWithinAuthority(BigDecimal taxAmount) {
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
     * Reinsurance premium archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePremiumWithinCapacity(BigDecimal grossAmount) {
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
     * Reinsurance premium re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePremiumWithinTolerance(BigDecimal grossAmount) {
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
     * Reinsurance premium recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsurancePremiumWithinLimit2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
