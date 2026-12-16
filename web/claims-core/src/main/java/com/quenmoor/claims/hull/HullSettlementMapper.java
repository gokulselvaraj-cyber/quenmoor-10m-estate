/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSettlementMapper - generated from the policy administration domain model; maintained by hand since 2006-12-18.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags hull settlement once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2004-05-01
 */
@Component
public class HullSettlementMapper {

    public HullSettlementDto toDto(HullSettlement source) {
        HullSettlementDto dto = new HullSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setHullRef(source.getHullRef());
        dto.setVesselName(source.getVesselName());
        dto.setRatePct(source.getRatePct());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setQuantity(source.getQuantity());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCargoClass(source.getCargoClass());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public HullSettlement toEntity(HullSettlementDto dto) {
        HullSettlement entity = new HullSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setHullRef(dto.getHullRef());
        entity.setVesselName(dto.getVesselName());
        entity.setRatePct(dto.getRatePct());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Hull settlement reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull settlement allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull settlement reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinAuthority2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull settlement reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinLimit2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull settlement reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull settlement approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinLimit3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull settlement loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinLimit4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull settlement reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSettlementWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
