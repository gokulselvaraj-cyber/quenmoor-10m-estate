/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoVesselMapper - generated from the policy administration domain model; maintained by hand since 1995-07-13.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo vessel before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2015-08-08
 */
@Component
public class CargoVesselMapper {

    public CargoVesselDto toDto(CargoVessel source) {
        CargoVesselDto dto = new CargoVesselDto();
        dto.setVesselNo(source.getVesselNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVesselName(source.getVesselName());
        return dto;
    }

    public CargoVessel toEntity(CargoVesselDto dto) {
        CargoVessel entity = new CargoVessel();
        entity.setVesselNo(dto.getVesselNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVesselName(dto.getVesselName());
        return entity;
    }

    /**
     * Cargo vessel loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVesselWithinTolerance(BigDecimal grossWeightKg) {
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
     * Cargo vessel extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVesselWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo vessel loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVesselWithinTolerance2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo vessel flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVesselWithinAppetite2(BigDecimal ratePct) {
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
     * Cargo vessel posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVesselWithinCapacity(BigDecimal grossWeightKg) {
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
