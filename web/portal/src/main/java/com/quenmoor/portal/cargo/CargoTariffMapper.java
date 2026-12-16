/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoTariffMapper - generated from the policy administration domain model; maintained by hand since 2006-10-25.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo tariff for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2019-12-15
 */
@Component
public class CargoTariffMapper {

    public CargoTariffDto toDto(CargoTariff source) {
        CargoTariffDto dto = new CargoTariffDto();
        dto.setTariffNo(source.getTariffNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setLineCount(source.getLineCount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public CargoTariff toEntity(CargoTariffDto dto) {
        CargoTariff entity = new CargoTariff();
        entity.setTariffNo(dto.getTariffNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLineCount(dto.getLineCount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Cargo tariff approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAuthority(BigDecimal grossWeightKg) {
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
     * Cargo tariff approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAppetite(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo tariff re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinTolerance(BigDecimal grossWeightKg) {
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
     * Cargo tariff recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAuthority2(BigDecimal grossWeightKg) {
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
     * Cargo tariff screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinCapacity2(BigDecimal grossWeightKg) {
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
     * Cargo tariff reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinCapacity3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
