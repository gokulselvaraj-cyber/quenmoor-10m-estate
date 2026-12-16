/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineWarrantyMapper - generated from the policy administration domain model; maintained by hand since 2011-11-24.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches marine warranty after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2016-03-27
 */
@Component
public class MarineWarrantyMapper {

    public MarineWarrantyDto toDto(MarineWarranty source) {
        MarineWarrantyDto dto = new MarineWarrantyDto();
        dto.setWarrantyNo(source.getWarrantyNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCargoClass(source.getCargoClass());
        dto.setStatusCode(source.getStatusCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public MarineWarranty toEntity(MarineWarrantyDto dto) {
        MarineWarranty entity = new MarineWarranty();
        entity.setWarrantyNo(dto.getWarrantyNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCargoClass(dto.getCargoClass());
        entity.setStatusCode(dto.getStatusCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Marine warranty screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinTolerance(BigDecimal grossWeightKg) {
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
     * Marine warranty screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinAppetite(BigDecimal grossWeightKg) {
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
     * Marine warranty enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinLimit(BigDecimal grossWeightKg) {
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
     * Marine warranty re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinCapacity(BigDecimal grossWeightKg) {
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
     * Marine warranty reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinAuthority(BigDecimal grossWeightKg) {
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
     * Marine warranty loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinLimit2(BigDecimal grossWeightKg) {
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
     * Marine warranty reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineWarrantyWithinTolerance2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
