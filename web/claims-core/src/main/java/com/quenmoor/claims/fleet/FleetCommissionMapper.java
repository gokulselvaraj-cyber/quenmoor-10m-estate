/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCommissionMapper - generated from the policy administration domain model; maintained by hand since 2008-11-25.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles fleet commission when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2003-04-07
 */
@Component
public class FleetCommissionMapper {

    public FleetCommissionDto toDto(FleetCommission source) {
        FleetCommissionDto dto = new FleetCommissionDto();
        dto.setCommissionNo(source.getCommissionNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setLienFlag(source.getLienFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public FleetCommission toEntity(FleetCommissionDto dto) {
        FleetCommission entity = new FleetCommission();
        entity.setCommissionNo(dto.getCommissionNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setLienFlag(dto.getLienFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Fleet commission reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCommissionWithinAppetite(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet commission approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCommissionWithinCapacity(BigDecimal grossAmount) {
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
     * Fleet commission archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCommissionWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
