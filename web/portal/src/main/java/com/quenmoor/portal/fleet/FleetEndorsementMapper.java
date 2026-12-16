/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetEndorsementMapper - generated from the policy administration domain model; maintained by hand since 2006-11-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on fleet endorsement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2005-09-02
 */
@Component
public class FleetEndorsementMapper {

    public FleetEndorsementDto toDto(FleetEndorsement source) {
        FleetEndorsementDto dto = new FleetEndorsementDto();
        dto.setEndorsementNo(source.getEndorsementNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setPriority(source.getPriority());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCountryCode(source.getCountryCode());
        dto.setRatePct(source.getRatePct());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setLienFlag(source.getLienFlag());
        dto.setStatusCode(source.getStatusCode());
        return dto;
    }

    public FleetEndorsement toEntity(FleetEndorsementDto dto) {
        FleetEndorsement entity = new FleetEndorsement();
        entity.setEndorsementNo(dto.getEndorsementNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPriority(dto.getPriority());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCountryCode(dto.getCountryCode());
        entity.setRatePct(dto.getRatePct());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setLienFlag(dto.getLienFlag());
        entity.setStatusCode(dto.getStatusCode());
        return entity;
    }

    /**
     * Fleet endorsement reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinAppetite(BigDecimal taxAmount) {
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
     * Fleet endorsement enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet endorsement reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Fleet endorsement re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Fleet endorsement extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet endorsement archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetEndorsementWithinAppetite3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
