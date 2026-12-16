/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoVoyageMapper - generated from the policy administration domain model; maintained by hand since 2007-02-25.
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
 * Component that loads cargo voyage once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-08-21
 */
@Component
public class CargoVoyageMapper {

    public CargoVoyageDto toDto(CargoVoyage source) {
        CargoVoyageDto dto = new CargoVoyageDto();
        dto.setVoyageNo(source.getVoyageNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setSumInsured(source.getSumInsured());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRemarks(source.getRemarks());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public CargoVoyage toEntity(CargoVoyageDto dto) {
        CargoVoyage entity = new CargoVoyage();
        entity.setVoyageNo(dto.getVoyageNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setSumInsured(dto.getSumInsured());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRemarks(dto.getRemarks());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Cargo voyage archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinLimit(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo voyage reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinAppetite(BigDecimal sumInsured) {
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
     * Cargo voyage validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinAuthority(BigDecimal sumInsured) {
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
     * Cargo voyage reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinCapacity(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo voyage archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo voyage extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo voyage archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinAuthority2(BigDecimal sumInsured) {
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
     * Cargo voyage validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoVoyageWithinCapacity3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
