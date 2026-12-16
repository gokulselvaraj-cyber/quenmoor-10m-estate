/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCoverageMapper - generated from the policy administration domain model; maintained by hand since 2018-01-05.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit coverage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2019-08-27
 */
@Component
public class TransitCoverageMapper {

    public TransitCoverageDto toDto(TransitCoverage source) {
        TransitCoverageDto dto = new TransitCoverageDto();
        dto.setCoverageNo(source.getCoverageNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setPriority(source.getPriority());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVesselName(source.getVesselName());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setTreatyRef(source.getTreatyRef());
        return dto;
    }

    public TransitCoverage toEntity(TransitCoverageDto dto) {
        TransitCoverage entity = new TransitCoverage();
        entity.setCoverageNo(dto.getCoverageNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setPriority(dto.getPriority());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVesselName(dto.getVesselName());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setTreatyRef(dto.getTreatyRef());
        return entity;
    }

    /**
     * Transit coverage reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit coverage reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit coverage recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinLimit2(BigDecimal grossWeightKg) {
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
     * Transit coverage recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit coverage allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinAppetite(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit coverage reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinAppetite2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit coverage flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit coverage reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCoverageWithinAppetite3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
