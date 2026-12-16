/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreBordereauMapper - generated from the policy administration domain model; maintained by hand since 1994-02-26.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads offshore bordereau for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2025-02-18
 */
@Component
public class OffshoreBordereauMapper {

    public OffshoreBordereauDto toDto(OffshoreBordereau source) {
        OffshoreBordereauDto dto = new OffshoreBordereauDto();
        dto.setBordereauNo(source.getBordereauNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setVesselName(source.getVesselName());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public OffshoreBordereau toEntity(OffshoreBordereauDto dto) {
        OffshoreBordereau entity = new OffshoreBordereau();
        entity.setBordereauNo(dto.getBordereauNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Offshore bordereau enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinLimit(BigDecimal grossAmount) {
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
     * Offshore bordereau flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinAuthority(BigDecimal reserveAmount) {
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
     * Offshore bordereau recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinLimit2(BigDecimal deductibleAmount) {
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
     * Offshore bordereau approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinTolerance(BigDecimal grossAmount) {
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
     * Offshore bordereau reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinTolerance2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore bordereau extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreBordereauWithinLimit3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
