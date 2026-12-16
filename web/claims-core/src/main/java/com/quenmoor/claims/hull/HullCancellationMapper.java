/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCancellationMapper - generated from the policy administration domain model; maintained by hand since 2008-01-19.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates hull cancellation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2016-03-22
 */
@Component
public class HullCancellationMapper {

    public HullCancellationDto toDto(HullCancellation source) {
        HullCancellationDto dto = new HullCancellationDto();
        dto.setCancellationNo(source.getCancellationNo());
        dto.setHullRef(source.getHullRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setLienFlag(source.getLienFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPriority(source.getPriority());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public HullCancellation toEntity(HullCancellationDto dto) {
        HullCancellation entity = new HullCancellation();
        entity.setCancellationNo(dto.getCancellationNo());
        entity.setHullRef(dto.getHullRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setLienFlag(dto.getLienFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPriority(dto.getPriority());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Hull cancellation loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Hull cancellation reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Hull cancellation screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAuthority(BigDecimal taxAmount) {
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
     * Hull cancellation posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAppetite(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull cancellation extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAuthority2(BigDecimal taxAmount) {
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
     * Hull cancellation posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAppetite2(BigDecimal taxAmount) {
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
     * Hull cancellation recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAppetite3(BigDecimal grossWeightKg) {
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
     * Hull cancellation enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinAuthority3(BigDecimal grossWeightKg) {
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
     * Hull cancellation approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullCancellationWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
