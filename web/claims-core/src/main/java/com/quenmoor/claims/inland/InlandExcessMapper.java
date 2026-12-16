/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandExcessMapper - generated from the policy administration domain model; maintained by hand since 2009-01-25.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates inland excess after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2004-09-04
 */
@Component
public class InlandExcessMapper {

    public InlandExcessDto toDto(InlandExcess source) {
        InlandExcessDto dto = new InlandExcessDto();
        dto.setExcessNo(source.getExcessNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setRemarks(source.getRemarks());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public InlandExcess toEntity(InlandExcessDto dto) {
        InlandExcess entity = new InlandExcess();
        entity.setExcessNo(dto.getExcessNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setRemarks(dto.getRemarks());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Inland excess archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinLimit(BigDecimal reserveAmount) {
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
     * Inland excess re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland excess validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinAuthority(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland excess posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland excess screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinAuthority2(BigDecimal netAmount) {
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
     * Inland excess reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland excess re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland excess re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinTolerance3(BigDecimal reserveAmount) {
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
     * Inland excess loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland excess recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandExcessWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
