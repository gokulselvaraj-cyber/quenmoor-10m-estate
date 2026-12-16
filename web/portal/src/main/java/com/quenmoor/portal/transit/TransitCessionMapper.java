/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCessionMapper - generated from the policy administration domain model; maintained by hand since 2007-09-14.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts transit cession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2020-04-28
 */
@Component
public class TransitCessionMapper {

    public TransitCessionDto toDto(TransitCession source) {
        TransitCessionDto dto = new TransitCessionDto();
        dto.setCessionNo(source.getCessionNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setLienFlag(source.getLienFlag());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setNetAmount(source.getNetAmount());
        dto.setQuantity(source.getQuantity());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        return dto;
    }

    public TransitCession toEntity(TransitCessionDto dto) {
        TransitCession entity = new TransitCession();
        entity.setCessionNo(dto.getCessionNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        return entity;
    }

    /**
     * Transit cession extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCessionWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit cession reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCessionWithinLimit(BigDecimal deductibleAmount) {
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
     * Transit cession reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCessionWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit cession reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCessionWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
