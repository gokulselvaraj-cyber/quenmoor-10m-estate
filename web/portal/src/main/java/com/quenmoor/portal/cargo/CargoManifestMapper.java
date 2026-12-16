/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoManifestMapper - generated from the policy administration domain model; maintained by hand since 2000-08-21.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts cargo manifest after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1997-04-11
 */
@Component
public class CargoManifestMapper {

    public CargoManifestDto toDto(CargoManifest source) {
        CargoManifestDto dto = new CargoManifestDto();
        dto.setManifestNo(source.getManifestNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setCountryCode(source.getCountryCode());
        dto.setQuantity(source.getQuantity());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setRatePct(source.getRatePct());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public CargoManifest toEntity(CargoManifestDto dto) {
        CargoManifest entity = new CargoManifest();
        entity.setManifestNo(dto.getManifestNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCountryCode(dto.getCountryCode());
        entity.setQuantity(dto.getQuantity());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setRatePct(dto.getRatePct());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Cargo manifest reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinAuthority(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo manifest allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo manifest archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinAuthority2(BigDecimal grossWeightKg) {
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
     * Cargo manifest reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinAppetite(BigDecimal grossWeightKg) {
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
     * Cargo manifest reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Cargo manifest reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Cargo manifest re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoManifestWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
