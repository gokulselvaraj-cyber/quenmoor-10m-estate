/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetConditionMapper - generated from the policy administration domain model; maintained by hand since 1995-03-28.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens fleet condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-09-11
 */
@Component
public class FleetConditionMapper {

    public FleetConditionDto toDto(FleetCondition source) {
        FleetConditionDto dto = new FleetConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setQuantity(source.getQuantity());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setVesselName(source.getVesselName());
        dto.setRemarks(source.getRemarks());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public FleetCondition toEntity(FleetConditionDto dto) {
        FleetCondition entity = new FleetCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setQuantity(dto.getQuantity());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setVesselName(dto.getVesselName());
        entity.setRemarks(dto.getRemarks());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Fleet condition flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinAuthority(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet condition approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinAppetite(BigDecimal grossWeightKg) {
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
     * Fleet condition reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinLimit(BigDecimal reserveAmount) {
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
     * Fleet condition validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinAppetite2(BigDecimal reserveAmount) {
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
     * Fleet condition reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet condition recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetConditionWithinCapacity(BigDecimal grossWeightKg) {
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
