/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandConditionMapper - generated from the policy administration domain model; maintained by hand since 2022-11-14.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates inland condition when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2021-09-13
 */
@Component
public class InlandConditionMapper {

    public InlandConditionDto toDto(InlandCondition source) {
        InlandConditionDto dto = new InlandConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setPriority(source.getPriority());
        dto.setLienFlag(source.getLienFlag());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCountryCode(source.getCountryCode());
        dto.setStatusCode(source.getStatusCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRemarks(source.getRemarks());
        return dto;
    }

    public InlandCondition toEntity(InlandConditionDto dto) {
        InlandCondition entity = new InlandCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setPriority(dto.getPriority());
        entity.setLienFlag(dto.getLienFlag());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCountryCode(dto.getCountryCode());
        entity.setStatusCode(dto.getStatusCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRemarks(dto.getRemarks());
        return entity;
    }

    /**
     * Inland condition allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Inland condition archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Inland condition reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinLimit2(BigDecimal grossWeightKg) {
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
     * Inland condition reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinTolerance(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland condition reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinTolerance2(BigDecimal grossWeightKg) {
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
     * Inland condition approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinCapacity(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland condition reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinLimit3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland condition archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinLimit4(BigDecimal grossWeightKg) {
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
     * Inland condition re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinAppetite2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland condition recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinCapacity2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland condition allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandConditionWithinTolerance3(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
