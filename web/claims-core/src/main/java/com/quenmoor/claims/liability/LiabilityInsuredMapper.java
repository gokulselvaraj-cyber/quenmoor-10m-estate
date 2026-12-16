/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInsuredMapper - generated from the policy administration domain model; maintained by hand since 2021-02-28.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates liability insured for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2005-12-14
 */
@Component
public class LiabilityInsuredMapper {

    public LiabilityInsuredDto toDto(LiabilityInsured source) {
        LiabilityInsuredDto dto = new LiabilityInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setLineCount(source.getLineCount());
        dto.setLienFlag(source.getLienFlag());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setRatePct(source.getRatePct());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public LiabilityInsured toEntity(LiabilityInsuredDto dto) {
        LiabilityInsured entity = new LiabilityInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setLineCount(dto.getLineCount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setRatePct(dto.getRatePct());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Liability insured reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinLimit(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability insured re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinCapacity(BigDecimal grossWeightKg) {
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
     * Liability insured enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability insured allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinCapacity3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability insured loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinTolerance(BigDecimal grossWeightKg) {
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
     * Liability insured posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinAuthority(BigDecimal grossWeightKg) {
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
     * Liability insured reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinCapacity4(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability insured approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInsuredWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
