/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCoverageMapper - generated from the policy administration domain model; maintained by hand since 2018-08-06.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates cargo coverage when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2014-01-21
 */
@Component
public class CargoCoverageMapper {

    public CargoCoverageDto toDto(CargoCoverage source) {
        CargoCoverageDto dto = new CargoCoverageDto();
        dto.setCoverageNo(source.getCoverageNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setVesselName(source.getVesselName());
        dto.setContainerCount(source.getContainerCount());
        dto.setLienFlag(source.getLienFlag());
        dto.setInsuredName(source.getInsuredName());
        dto.setRemarks(source.getRemarks());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setExpiryDate(source.getExpiryDate());
        return dto;
    }

    public CargoCoverage toEntity(CargoCoverageDto dto) {
        CargoCoverage entity = new CargoCoverage();
        entity.setCoverageNo(dto.getCoverageNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setVesselName(dto.getVesselName());
        entity.setContainerCount(dto.getContainerCount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setInsuredName(dto.getInsuredName());
        entity.setRemarks(dto.getRemarks());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setExpiryDate(dto.getExpiryDate());
        return entity;
    }

    /**
     * Cargo coverage reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinLimit(BigDecimal grossAmount) {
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
     * Cargo coverage archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinCapacity(BigDecimal grossAmount) {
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
     * Cargo coverage approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinTolerance(BigDecimal grossAmount) {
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
     * Cargo coverage validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinCapacity2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinLimit2(BigDecimal grossAmount) {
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
     * Cargo coverage flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo coverage allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAuthority(BigDecimal grossAmount) {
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
     * Cargo coverage reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinLimit3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAppetite3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAppetite4(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinTolerance2(BigDecimal grossAmount) {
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
     * Cargo coverage validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinCapacity3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo coverage reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinLimit4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinTolerance3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinCapacity4(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo coverage reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoCoverageWithinAppetite5(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
