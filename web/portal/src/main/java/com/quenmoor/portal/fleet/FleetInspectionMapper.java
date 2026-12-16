/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetInspectionMapper - generated from the policy administration domain model; maintained by hand since 2000-04-21.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet inspection ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2003-11-17
 */
@Component
public class FleetInspectionMapper {

    public FleetInspectionDto toDto(FleetInspection source) {
        FleetInspectionDto dto = new FleetInspectionDto();
        dto.setInspectionNo(source.getInspectionNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setRatePct(source.getRatePct());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setContactEmail(source.getContactEmail());
        dto.setSumInsured(source.getSumInsured());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setStatusCode(source.getStatusCode());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public FleetInspection toEntity(FleetInspectionDto dto) {
        FleetInspection entity = new FleetInspection();
        entity.setInspectionNo(dto.getInspectionNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setRatePct(dto.getRatePct());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSumInsured(dto.getSumInsured());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setStatusCode(dto.getStatusCode());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Fleet inspection reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInspectionWithinLimit(BigDecimal sumInsured) {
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
     * Fleet inspection recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInspectionWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet inspection reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetInspectionWithinCapacity(BigDecimal sumInsured) {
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
