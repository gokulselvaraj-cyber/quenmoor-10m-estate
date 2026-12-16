/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullAllocationMapper - generated from the policy administration domain model; maintained by hand since 2001-07-08.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull allocation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1999-12-21
 */
@Component
public class HullAllocationMapper {

    public HullAllocationDto toDto(HullAllocation source) {
        HullAllocationDto dto = new HullAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setHullRef(source.getHullRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCountryCode(source.getCountryCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setQuantity(source.getQuantity());
        dto.setPriority(source.getPriority());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public HullAllocation toEntity(HullAllocationDto dto) {
        HullAllocation entity = new HullAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setHullRef(dto.getHullRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCountryCode(dto.getCountryCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setQuantity(dto.getQuantity());
        entity.setPriority(dto.getPriority());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Hull allocation reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull allocation re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull allocation re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinLimit(BigDecimal netAmount) {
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
     * Hull allocation archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority2(BigDecimal reserveAmount) {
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
     * Hull allocation re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull allocation loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinLimit3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull allocation validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull allocation recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull allocation recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinTolerance2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull allocation enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority4(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull allocation re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority5(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull allocation archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullAllocationWithinAuthority6(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
