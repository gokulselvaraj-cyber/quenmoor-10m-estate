/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPortMapper - generated from the policy administration domain model; maintained by hand since 2001-02-03.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates transit port after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2011-04-04
 */
@Component
public class TransitPortMapper {

    public TransitPortDto toDto(TransitPort source) {
        TransitPortDto dto = new TransitPortDto();
        dto.setPortNo(source.getPortNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setSumInsured(source.getSumInsured());
        dto.setQuantity(source.getQuantity());
        dto.setPriority(source.getPriority());
        dto.setNetAmount(source.getNetAmount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public TransitPort toEntity(TransitPortDto dto) {
        TransitPort entity = new TransitPort();
        entity.setPortNo(dto.getPortNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setSumInsured(dto.getSumInsured());
        entity.setQuantity(dto.getQuantity());
        entity.setPriority(dto.getPriority());
        entity.setNetAmount(dto.getNetAmount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Transit port reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinTolerance(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit port re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinTolerance2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit port recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit port loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinLimit(BigDecimal sumInsured) {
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
     * Transit port reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit port enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPortWithinLimit3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
