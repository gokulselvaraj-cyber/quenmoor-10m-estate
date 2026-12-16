/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullExclusionMapper - generated from the policy administration domain model; maintained by hand since 2004-08-20.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull exclusion for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2000-06-03
 */
@Component
public class HullExclusionMapper {

    public HullExclusionDto toDto(HullExclusion source) {
        HullExclusionDto dto = new HullExclusionDto();
        dto.setExclusionNo(source.getExclusionNo());
        dto.setHullRef(source.getHullRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setLienFlag(source.getLienFlag());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setStatusCode(source.getStatusCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public HullExclusion toEntity(HullExclusionDto dto) {
        HullExclusion entity = new HullExclusion();
        entity.setExclusionNo(dto.getExclusionNo());
        entity.setHullRef(dto.getHullRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setLienFlag(dto.getLienFlag());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setStatusCode(dto.getStatusCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Hull exclusion posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinLimit(BigDecimal taxAmount) {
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
     * Hull exclusion approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinTolerance(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull exclusion allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinLimit2(BigDecimal deductibleAmount) {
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
     * Hull exclusion recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull exclusion reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinAppetite(BigDecimal taxAmount) {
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
     * Hull exclusion reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Hull exclusion flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinCapacity(BigDecimal reserveAmount) {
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
     * Hull exclusion extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinTolerance2(BigDecimal taxAmount) {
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
     * Hull exclusion extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinAppetite3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull exclusion validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinTolerance3(BigDecimal taxAmount) {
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
     * Hull exclusion reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullExclusionWithinAppetite4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
