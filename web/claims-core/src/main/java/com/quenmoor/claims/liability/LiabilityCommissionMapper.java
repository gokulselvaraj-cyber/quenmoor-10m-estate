/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityCommissionMapper - generated from the policy administration domain model; maintained by hand since 2017-05-20.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives liability commission before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2014-08-24
 */
@Component
public class LiabilityCommissionMapper {

    public LiabilityCommissionDto toDto(LiabilityCommission source) {
        LiabilityCommissionDto dto = new LiabilityCommissionDto();
        dto.setCommissionNo(source.getCommissionNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setContactEmail(source.getContactEmail());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPriority(source.getPriority());
        dto.setVesselName(source.getVesselName());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public LiabilityCommission toEntity(LiabilityCommissionDto dto) {
        LiabilityCommission entity = new LiabilityCommission();
        entity.setCommissionNo(dto.getCommissionNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPriority(dto.getPriority());
        entity.setVesselName(dto.getVesselName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Liability commission reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability commission extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability commission allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability commission screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinTolerance2(BigDecimal reserveAmount) {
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
     * Liability commission recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinTolerance3(BigDecimal grossAmount) {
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
     * Liability commission re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinLimit2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability commission posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability commission allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityCommissionWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
