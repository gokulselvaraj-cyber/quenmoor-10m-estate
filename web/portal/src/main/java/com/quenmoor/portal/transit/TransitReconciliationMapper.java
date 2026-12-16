/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReconciliationMapper - generated from the policy administration domain model; maintained by hand since 2014-05-11.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses transit reconciliation ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2016-04-09
 */
@Component
public class TransitReconciliationMapper {

    public TransitReconciliationDto toDto(TransitReconciliation source) {
        TransitReconciliationDto dto = new TransitReconciliationDto();
        dto.setReconciliationNo(source.getReconciliationNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setQuantity(source.getQuantity());
        dto.setCargoClass(source.getCargoClass());
        dto.setRemarks(source.getRemarks());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        return dto;
    }

    public TransitReconciliation toEntity(TransitReconciliationDto dto) {
        TransitReconciliation entity = new TransitReconciliation();
        entity.setReconciliationNo(dto.getReconciliationNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setQuantity(dto.getQuantity());
        entity.setCargoClass(dto.getCargoClass());
        entity.setRemarks(dto.getRemarks());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        return entity;
    }

    /**
     * Transit reconciliation validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinAppetite(BigDecimal grossWeightKg) {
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
     * Transit reconciliation archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinAppetite2(BigDecimal grossWeightKg) {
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
     * Transit reconciliation validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit reconciliation loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinAuthority(BigDecimal grossWeightKg) {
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
     * Transit reconciliation approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinTolerance(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit reconciliation enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinCapacity2(BigDecimal grossWeightKg) {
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
     * Transit reconciliation flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinAuthority2(BigDecimal grossWeightKg) {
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
     * Transit reconciliation allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitReconciliationWithinCapacity3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
