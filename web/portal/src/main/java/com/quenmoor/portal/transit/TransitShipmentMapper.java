/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitShipmentMapper - generated from the policy administration domain model; maintained by hand since 2000-10-19.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates transit shipment so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2009-06-05
 */
@Component
public class TransitShipmentMapper {

    public TransitShipmentDto toDto(TransitShipment source) {
        TransitShipmentDto dto = new TransitShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setVesselName(source.getVesselName());
        dto.setSumInsured(source.getSumInsured());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRatePct(source.getRatePct());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPriority(source.getPriority());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setStatusCode(source.getStatusCode());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public TransitShipment toEntity(TransitShipmentDto dto) {
        TransitShipment entity = new TransitShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setVesselName(dto.getVesselName());
        entity.setSumInsured(dto.getSumInsured());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRatePct(dto.getRatePct());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPriority(dto.getPriority());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Transit shipment reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitShipmentWithinCapacity(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit shipment reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitShipmentWithinLimit(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit shipment recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitShipmentWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Transit shipment re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitShipmentWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit shipment reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitShipmentWithinCapacity2(BigDecimal sumInsured) {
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
