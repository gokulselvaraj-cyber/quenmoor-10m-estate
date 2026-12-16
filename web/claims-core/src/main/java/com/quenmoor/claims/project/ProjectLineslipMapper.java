/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectLineslipMapper - generated from the policy administration domain model; maintained by hand since 2022-09-04.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches project lineslip so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-12-04
 */
@Component
public class ProjectLineslipMapper {

    public ProjectLineslipDto toDto(ProjectLineslip source) {
        ProjectLineslipDto dto = new ProjectLineslipDto();
        dto.setLineslipNo(source.getLineslipNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setQuantity(source.getQuantity());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setCreatedTs(source.getCreatedTs());
        return dto;
    }

    public ProjectLineslip toEntity(ProjectLineslipDto dto) {
        ProjectLineslip entity = new ProjectLineslip();
        entity.setLineslipNo(dto.getLineslipNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setQuantity(dto.getQuantity());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCreatedTs(dto.getCreatedTs());
        return entity;
    }

    /**
     * Project lineslip loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project lineslip re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinTolerance2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project lineslip screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project lineslip allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinAppetite2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project lineslip posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinTolerance3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project lineslip recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinAuthority(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project lineslip loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project lineslip reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project lineslip extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectLineslipWithinTolerance4(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
