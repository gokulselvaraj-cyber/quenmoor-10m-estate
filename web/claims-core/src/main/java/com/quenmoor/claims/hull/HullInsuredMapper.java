/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInsuredMapper - generated from the policy administration domain model; maintained by hand since 1994-08-03.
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
 * Component that posts hull insured before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2003-03-24
 */
@Component
public class HullInsuredMapper {

    public HullInsuredDto toDto(HullInsured source) {
        HullInsuredDto dto = new HullInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setHullRef(source.getHullRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRemarks(source.getRemarks());
        dto.setContainerCount(source.getContainerCount());
        dto.setQuantity(source.getQuantity());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRatePct(source.getRatePct());
        dto.setCargoClass(source.getCargoClass());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public HullInsured toEntity(HullInsuredDto dto) {
        HullInsured entity = new HullInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setHullRef(dto.getHullRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRemarks(dto.getRemarks());
        entity.setContainerCount(dto.getContainerCount());
        entity.setQuantity(dto.getQuantity());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRatePct(dto.getRatePct());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Hull insured screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinCapacity(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Hull insured allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Hull insured screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinCapacity2(BigDecimal ratePct) {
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
     * Hull insured posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinAuthority2(BigDecimal ratePct) {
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
     * Hull insured approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Hull insured extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Hull insured loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInsuredWithinLimit2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
