/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCommissionMapper - generated from the policy administration domain model; maintained by hand since 2004-05-12.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives inland commission before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1994-04-13
 */
@Component
public class InlandCommissionMapper {

    public InlandCommissionDto toDto(InlandCommission source) {
        InlandCommissionDto dto = new InlandCommissionDto();
        dto.setCommissionNo(source.getCommissionNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRemarks(source.getRemarks());
        dto.setLienFlag(source.getLienFlag());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setContainerCount(source.getContainerCount());
        dto.setPriority(source.getPriority());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setVesselName(source.getVesselName());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public InlandCommission toEntity(InlandCommissionDto dto) {
        InlandCommission entity = new InlandCommission();
        entity.setCommissionNo(dto.getCommissionNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRemarks(dto.getRemarks());
        entity.setLienFlag(dto.getLienFlag());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPriority(dto.getPriority());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Inland commission allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland commission enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinAuthority(BigDecimal taxAmount) {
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
     * Inland commission allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinAuthority2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland commission enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland commission allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland commission archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCommissionWithinCapacity(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
