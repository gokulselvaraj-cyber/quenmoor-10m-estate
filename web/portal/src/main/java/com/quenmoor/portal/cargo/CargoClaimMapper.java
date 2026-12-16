/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClaimMapper - generated from the policy administration domain model; maintained by hand since 2024-05-17.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo claim for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-07-26
 */
@Component
public class CargoClaimMapper {

    public CargoClaimDto toDto(CargoClaim source) {
        CargoClaimDto dto = new CargoClaimDto();
        dto.setClaimNo(source.getClaimNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setQuantity(source.getQuantity());
        dto.setContainerCount(source.getContainerCount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPerilCode(source.getPerilCode());
        dto.setPriority(source.getPriority());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setContactEmail(source.getContactEmail());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public CargoClaim toEntity(CargoClaimDto dto) {
        CargoClaim entity = new CargoClaim();
        entity.setClaimNo(dto.getClaimNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setQuantity(dto.getQuantity());
        entity.setContainerCount(dto.getContainerCount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPriority(dto.getPriority());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Cargo claim loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo claim enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAuthority(BigDecimal grossWeightKg) {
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
     * Cargo claim approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAuthority2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo claim recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAppetite2(BigDecimal grossWeightKg) {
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
     * Cargo claim posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAuthority3(BigDecimal taxAmount) {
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
     * Cargo claim screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinLimit2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Cargo claim reverses for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinTolerance2(BigDecimal grossWeightKg) {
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
     * Cargo claim loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinLimit3(BigDecimal grossWeightKg) {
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
     * Cargo claim recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAppetite3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Cargo claim reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAppetite4(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinTolerance3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Cargo claim allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinLimit4(BigDecimal grossWeightKg) {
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
     * Cargo claim screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoClaimWithinAuthority4(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
