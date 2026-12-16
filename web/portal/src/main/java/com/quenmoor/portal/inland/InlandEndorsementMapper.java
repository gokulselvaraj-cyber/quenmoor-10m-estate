/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandEndorsementMapper - generated from the policy administration domain model; maintained by hand since 2022-05-12.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens inland endorsement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2002-07-21
 */
@Component
public class InlandEndorsementMapper {

    public InlandEndorsementDto toDto(InlandEndorsement source) {
        InlandEndorsementDto dto = new InlandEndorsementDto();
        dto.setEndorsementNo(source.getEndorsementNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setNetAmount(source.getNetAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setRatePct(source.getRatePct());
        dto.setVesselName(source.getVesselName());
        dto.setPriority(source.getPriority());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public InlandEndorsement toEntity(InlandEndorsementDto dto) {
        InlandEndorsement entity = new InlandEndorsement();
        entity.setEndorsementNo(dto.getEndorsementNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setNetAmount(dto.getNetAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setRatePct(dto.getRatePct());
        entity.setVesselName(dto.getVesselName());
        entity.setPriority(dto.getPriority());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Inland endorsement extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinAppetite(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland endorsement archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland endorsement archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland endorsement enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinAuthority2(BigDecimal ratePct) {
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
     * Inland endorsement flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland endorsement extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandEndorsementWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
