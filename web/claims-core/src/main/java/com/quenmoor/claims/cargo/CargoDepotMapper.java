/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoDepotMapper - generated from the policy administration domain model; maintained by hand since 1994-02-01.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives cargo depot after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2010-01-03
 */
@Component
public class CargoDepotMapper {

    public CargoDepotDto toDto(CargoDepot source) {
        CargoDepotDto dto = new CargoDepotDto();
        dto.setDepotNo(source.getDepotNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setContainerCount(source.getContainerCount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setVesselName(source.getVesselName());
        dto.setCargoClass(source.getCargoClass());
        dto.setPerilCode(source.getPerilCode());
        dto.setExpiryDate(source.getExpiryDate());
        return dto;
    }

    public CargoDepot toEntity(CargoDepotDto dto) {
        CargoDepot entity = new CargoDepot();
        entity.setDepotNo(dto.getDepotNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setContainerCount(dto.getContainerCount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setVesselName(dto.getVesselName());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPerilCode(dto.getPerilCode());
        entity.setExpiryDate(dto.getExpiryDate());
        return entity;
    }

    /**
     * Cargo depot reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoDepotWithinAppetite(BigDecimal reserveAmount) {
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
     * Cargo depot allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoDepotWithinAppetite2(BigDecimal reserveAmount) {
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
     * Cargo depot posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoDepotWithinAppetite3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
