/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityShipmentMapper - generated from the policy administration domain model; maintained by hand since 1997-12-21.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates liability shipment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1997-02-13
 */
@Component
public class LiabilityShipmentMapper {

    public LiabilityShipmentDto toDto(LiabilityShipment source) {
        LiabilityShipmentDto dto = new LiabilityShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setQuantity(source.getQuantity());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCargoClass(source.getCargoClass());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRatePct(source.getRatePct());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public LiabilityShipment toEntity(LiabilityShipmentDto dto) {
        LiabilityShipment entity = new LiabilityShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setQuantity(dto.getQuantity());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRatePct(dto.getRatePct());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Liability shipment screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityShipmentWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability shipment reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityShipmentWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability shipment re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityShipmentWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Liability shipment loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityShipmentWithinAppetite(BigDecimal ratePct) {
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
     * Liability shipment approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityShipmentWithinAppetite2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
