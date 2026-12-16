/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetCessionMapper - generated from the policy administration domain model; maintained by hand since 2006-06-24.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet cession for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2012-06-03
 */
@Component
public class FleetCessionMapper {

    public FleetCessionDto toDto(FleetCession source) {
        FleetCessionDto dto = new FleetCessionDto();
        dto.setCessionNo(source.getCessionNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setNetAmount(source.getNetAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setRemarks(source.getRemarks());
        dto.setQuantity(source.getQuantity());
        dto.setLienFlag(source.getLienFlag());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public FleetCession toEntity(FleetCessionDto dto) {
        FleetCession entity = new FleetCession();
        entity.setCessionNo(dto.getCessionNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setNetAmount(dto.getNetAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setRemarks(dto.getRemarks());
        entity.setQuantity(dto.getQuantity());
        entity.setLienFlag(dto.getLienFlag());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Fleet cession reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCessionWithinTolerance(BigDecimal sumInsured) {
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
     * Fleet cession reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCessionWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet cession flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCessionWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet cession validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetCessionWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
