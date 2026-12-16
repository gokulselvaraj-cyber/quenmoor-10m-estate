/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSalvageMapper - generated from the policy administration domain model; maintained by hand since 1999-09-05.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull salvage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-01-11
 */
@Component
public class HullSalvageMapper {

    public HullSalvageDto toDto(HullSalvage source) {
        HullSalvageDto dto = new HullSalvageDto();
        dto.setSalvageNo(source.getSalvageNo());
        dto.setHullRef(source.getHullRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setNetAmount(source.getNetAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public HullSalvage toEntity(HullSalvageDto dto) {
        HullSalvage entity = new HullSalvage();
        entity.setSalvageNo(dto.getSalvageNo());
        entity.setHullRef(dto.getHullRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setNetAmount(dto.getNetAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Hull salvage re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinCapacity(BigDecimal ratePct) {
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
     * Hull salvage flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinAppetite(BigDecimal reserveAmount) {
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
     * Hull salvage reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinLimit(BigDecimal netAmount) {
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
     * Hull salvage loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull salvage reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinAppetite2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull salvage allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSalvageWithinAppetite3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
