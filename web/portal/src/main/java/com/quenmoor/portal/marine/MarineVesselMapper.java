/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineVesselMapper - generated from the policy administration domain model; maintained by hand since 2021-10-07.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates marine vessel ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1996-12-24
 */
@Component
public class MarineVesselMapper {

    public MarineVesselDto toDto(MarineVessel source) {
        MarineVesselDto dto = new MarineVesselDto();
        dto.setVesselNo(source.getVesselNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setRemarks(source.getRemarks());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVesselName(source.getVesselName());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setSumInsured(source.getSumInsured());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public MarineVessel toEntity(MarineVesselDto dto) {
        MarineVessel entity = new MarineVessel();
        entity.setVesselNo(dto.getVesselNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setRemarks(dto.getRemarks());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVesselName(dto.getVesselName());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setSumInsured(dto.getSumInsured());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Marine vessel validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineVesselWithinTolerance(BigDecimal reserveAmount) {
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
     * Marine vessel recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineVesselWithinLimit(BigDecimal deductibleAmount) {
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
     * Marine vessel archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineVesselWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
