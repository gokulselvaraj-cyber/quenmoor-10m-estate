/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineSalvageMapper - generated from the policy administration domain model; maintained by hand since 1997-07-24.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles marine salvage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2021-07-09
 */
@Component
public class MarineSalvageMapper {

    public MarineSalvageDto toDto(MarineSalvage source) {
        MarineSalvageDto dto = new MarineSalvageDto();
        dto.setSalvageNo(source.getSalvageNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setLineCount(source.getLineCount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setPriority(source.getPriority());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public MarineSalvage toEntity(MarineSalvageDto dto) {
        MarineSalvage entity = new MarineSalvage();
        entity.setSalvageNo(dto.getSalvageNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setLineCount(dto.getLineCount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPriority(dto.getPriority());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Marine salvage loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinCapacity2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine salvage approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinAppetite(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine salvage archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinAppetite2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinAppetite3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine salvage allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinTolerance2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinTolerance3(BigDecimal reserveAmount) {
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
     * Marine salvage reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinCapacity3(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine salvage reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinTolerance4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine salvage screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineSalvageWithinAppetite4(BigDecimal reserveAmount) {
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
