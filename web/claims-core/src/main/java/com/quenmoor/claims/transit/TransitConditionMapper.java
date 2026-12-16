/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitConditionMapper - generated from the policy administration domain model; maintained by hand since 2022-01-03.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates transit condition ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2000-05-28
 */
@Component
public class TransitConditionMapper {

    public TransitConditionDto toDto(TransitCondition source) {
        TransitConditionDto dto = new TransitConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPriority(source.getPriority());
        dto.setStatusCode(source.getStatusCode());
        dto.setCountryCode(source.getCountryCode());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        return dto;
    }

    public TransitCondition toEntity(TransitConditionDto dto) {
        TransitCondition entity = new TransitCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPriority(dto.getPriority());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCountryCode(dto.getCountryCode());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        return entity;
    }

    /**
     * Transit condition posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinTolerance(BigDecimal grossAmount) {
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
     * Transit condition screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit condition reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit condition loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinTolerance3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit condition reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit condition reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinTolerance4(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit condition extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinAppetite2(BigDecimal grossAmount) {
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
     * Transit condition extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinCapacity2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit condition reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitConditionWithinLimit(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
