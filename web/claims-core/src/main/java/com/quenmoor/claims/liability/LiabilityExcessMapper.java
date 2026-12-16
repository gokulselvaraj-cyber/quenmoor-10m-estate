/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityExcessMapper - generated from the policy administration domain model; maintained by hand since 2002-09-04.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts liability excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2010-12-06
 */
@Component
public class LiabilityExcessMapper {

    public LiabilityExcessDto toDto(LiabilityExcess source) {
        LiabilityExcessDto dto = new LiabilityExcessDto();
        dto.setExcessNo(source.getExcessNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setQuantity(source.getQuantity());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setPriority(source.getPriority());
        dto.setLienFlag(source.getLienFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public LiabilityExcess toEntity(LiabilityExcessDto dto) {
        LiabilityExcess entity = new LiabilityExcess();
        entity.setExcessNo(dto.getExcessNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setQuantity(dto.getQuantity());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setPriority(dto.getPriority());
        entity.setLienFlag(dto.getLienFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Liability excess validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinAppetite(BigDecimal grossWeightKg) {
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
     * Liability excess validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability excess enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability excess approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability excess re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinAuthority(BigDecimal grossWeightKg) {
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
     * Liability excess posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability excess validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability excess approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinAppetite3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability excess flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinLimit3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability excess flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability excess reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityExcessWithinAppetite4(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
