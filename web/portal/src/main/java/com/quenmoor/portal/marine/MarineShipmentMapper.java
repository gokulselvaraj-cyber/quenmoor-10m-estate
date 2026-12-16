/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineShipmentMapper - generated from the policy administration domain model; maintained by hand since 1996-10-17.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates marine shipment for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2018-08-11
 */
@Component
public class MarineShipmentMapper {

    public MarineShipmentDto toDto(MarineShipment source) {
        MarineShipmentDto dto = new MarineShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setPriority(source.getPriority());
        dto.setSumInsured(source.getSumInsured());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPerilCode(source.getPerilCode());
        dto.setRemarks(source.getRemarks());
        dto.setCountryCode(source.getCountryCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        return dto;
    }

    public MarineShipment toEntity(MarineShipmentDto dto) {
        MarineShipment entity = new MarineShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setPriority(dto.getPriority());
        entity.setSumInsured(dto.getSumInsured());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRemarks(dto.getRemarks());
        entity.setCountryCode(dto.getCountryCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        return entity;
    }

    /**
     * Marine shipment allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineShipmentWithinLimit(BigDecimal grossAmount) {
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
     * Marine shipment loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineShipmentWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine shipment approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineShipmentWithinAppetite(BigDecimal sumInsured) {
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
     * Marine shipment reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineShipmentWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
