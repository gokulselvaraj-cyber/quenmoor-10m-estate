/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitClaimMapper - generated from the policy administration domain model; maintained by hand since 2018-01-01.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives transit claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2019-03-20
 */
@Component
public class TransitClaimMapper {

    public TransitClaimDto toDto(TransitClaim source) {
        TransitClaimDto dto = new TransitClaimDto();
        dto.setClaimNo(source.getClaimNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setNetAmount(source.getNetAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setPerilCode(source.getPerilCode());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public TransitClaim toEntity(TransitClaimDto dto) {
        TransitClaim entity = new TransitClaim();
        entity.setClaimNo(dto.getClaimNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setNetAmount(dto.getNetAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setPerilCode(dto.getPerilCode());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Transit claim reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinCapacity(BigDecimal grossWeightKg) {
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
     * Transit claim posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit claim screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAppetite(BigDecimal deductibleAmount) {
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
     * Transit claim posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Transit claim loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinAppetite3(BigDecimal sumInsured) {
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
     * Transit claim validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinTolerance(BigDecimal netAmount) {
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
     * Transit claim allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitClaimWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
