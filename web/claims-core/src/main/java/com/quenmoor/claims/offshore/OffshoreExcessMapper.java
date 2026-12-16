/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreExcessMapper - generated from the policy administration domain model; maintained by hand since 2010-12-03.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on offshore excess for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2019-07-01
 */
@Component
public class OffshoreExcessMapper {

    public OffshoreExcessDto toDto(OffshoreExcess source) {
        OffshoreExcessDto dto = new OffshoreExcessDto();
        dto.setExcessNo(source.getExcessNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setContainerCount(source.getContainerCount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setVesselName(source.getVesselName());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public OffshoreExcess toEntity(OffshoreExcessDto dto) {
        OffshoreExcess entity = new OffshoreExcess();
        entity.setExcessNo(dto.getExcessNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setContainerCount(dto.getContainerCount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setVesselName(dto.getVesselName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Offshore excess enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinCapacity(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore excess loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore excess reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinTolerance(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore excess approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinCapacity2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore excess allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore excess allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinAppetite2(BigDecimal sumInsured) {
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
     * Offshore excess re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore excess approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinTolerance2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore excess reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinTolerance3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore excess recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreExcessWithinCapacity3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
