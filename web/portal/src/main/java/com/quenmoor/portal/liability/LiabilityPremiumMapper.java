/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityPremiumMapper - generated from the policy administration domain model; maintained by hand since 2005-03-14.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts liability premium when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2017-03-19
 */
@Component
public class LiabilityPremiumMapper {

    public LiabilityPremiumDto toDto(LiabilityPremium source) {
        LiabilityPremiumDto dto = new LiabilityPremiumDto();
        dto.setPremiumNo(source.getPremiumNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setPriority(source.getPriority());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setContactEmail(source.getContactEmail());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public LiabilityPremium toEntity(LiabilityPremiumDto dto) {
        LiabilityPremium entity = new LiabilityPremium();
        entity.setPremiumNo(dto.getPremiumNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setPriority(dto.getPriority());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setContactEmail(dto.getContactEmail());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Liability premium flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Liability premium loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Liability premium reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Liability premium approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Liability premium enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinAuthority2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability premium re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityPremiumWithinTolerance2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
