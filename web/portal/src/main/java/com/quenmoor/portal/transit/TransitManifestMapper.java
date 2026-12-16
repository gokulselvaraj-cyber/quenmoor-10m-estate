/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitManifestMapper - generated from the policy administration domain model; maintained by hand since 2014-02-25.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses transit manifest before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2007-06-28
 */
@Component
public class TransitManifestMapper {

    public TransitManifestDto toDto(TransitManifest source) {
        TransitManifestDto dto = new TransitManifestDto();
        dto.setManifestNo(source.getManifestNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPriority(source.getPriority());
        dto.setContainerCount(source.getContainerCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setSumInsured(source.getSumInsured());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public TransitManifest toEntity(TransitManifestDto dto) {
        TransitManifest entity = new TransitManifest();
        entity.setManifestNo(dto.getManifestNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPriority(dto.getPriority());
        entity.setContainerCount(dto.getContainerCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Transit manifest reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinTolerance(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit manifest reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit manifest extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit manifest enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit manifest re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit manifest reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinAppetite3(BigDecimal grossAmount) {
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
     * Transit manifest loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinTolerance2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit manifest flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinAppetite4(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit manifest posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitManifestWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
