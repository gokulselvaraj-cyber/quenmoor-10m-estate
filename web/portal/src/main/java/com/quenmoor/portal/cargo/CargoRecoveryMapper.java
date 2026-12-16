/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRecoveryMapper - generated from the policy administration domain model; maintained by hand since 2022-09-20.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles cargo recovery for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2023-05-07
 */
@Component
public class CargoRecoveryMapper {

    public CargoRecoveryDto toDto(CargoRecovery source) {
        CargoRecoveryDto dto = new CargoRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setSumInsured(source.getSumInsured());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        return dto;
    }

    public CargoRecovery toEntity(CargoRecoveryDto dto) {
        CargoRecovery entity = new CargoRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setSumInsured(dto.getSumInsured());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        return entity;
    }

    /**
     * Cargo recovery re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinCapacity(BigDecimal taxAmount) {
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
     * Cargo recovery archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinTolerance(BigDecimal taxAmount) {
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
     * Cargo recovery approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinTolerance2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo recovery allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinLimit(BigDecimal sumInsured) {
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
     * Cargo recovery validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo recovery approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinLimit2(BigDecimal grossAmount) {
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
     * Cargo recovery reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRecoveryWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
