/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCoverageMapper - generated from the policy administration domain model; maintained by hand since 2001-09-20.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates broker coverage when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2023-05-14
 */
@Component
public class BrokerCoverageMapper {

    public BrokerCoverageDto toDto(BrokerCoverage source) {
        BrokerCoverageDto dto = new BrokerCoverageDto();
        dto.setCoverageNo(source.getCoverageNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setRatePct(source.getRatePct());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCargoClass(source.getCargoClass());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setRemarks(source.getRemarks());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setQuantity(source.getQuantity());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public BrokerCoverage toEntity(BrokerCoverageDto dto) {
        BrokerCoverage entity = new BrokerCoverage();
        entity.setCoverageNo(dto.getCoverageNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setRatePct(dto.getRatePct());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setRemarks(dto.getRemarks());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setQuantity(dto.getQuantity());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Broker coverage allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinAuthority(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker coverage reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker coverage reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker coverage screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinAuthority2(BigDecimal deductibleAmount) {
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
     * Broker coverage approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker coverage archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCoverageWithinAuthority3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
