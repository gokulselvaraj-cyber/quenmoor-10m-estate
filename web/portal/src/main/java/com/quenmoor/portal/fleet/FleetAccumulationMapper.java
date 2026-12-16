/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetAccumulationMapper - generated from the policy administration domain model; maintained by hand since 2014-08-08.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates fleet accumulation for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2023-05-14
 */
@Component
public class FleetAccumulationMapper {

    public FleetAccumulationDto toDto(FleetAccumulation source) {
        FleetAccumulationDto dto = new FleetAccumulationDto();
        dto.setAccumulationNo(source.getAccumulationNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setLineCount(source.getLineCount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setPerilCode(source.getPerilCode());
        dto.setCountryCode(source.getCountryCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public FleetAccumulation toEntity(FleetAccumulationDto dto) {
        FleetAccumulation entity = new FleetAccumulation();
        entity.setAccumulationNo(dto.getAccumulationNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setLineCount(dto.getLineCount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Fleet accumulation reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet accumulation posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet accumulation posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet accumulation reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinTolerance2(BigDecimal grossWeightKg) {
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
     * Fleet accumulation approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetAccumulationWithinCapacity(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
