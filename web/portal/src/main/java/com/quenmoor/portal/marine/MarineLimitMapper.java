/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineLimitMapper - generated from the policy administration domain model; maintained by hand since 1998-08-09.
 */
package com.quenmoor.portal.marine;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates marine limit ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2017-08-20
 */
@Component
public class MarineLimitMapper {

    public MarineLimitDto toDto(MarineLimit source) {
        MarineLimitDto dto = new MarineLimitDto();
        dto.setLimitNo(source.getLimitNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setRemarks(source.getRemarks());
        dto.setCountryCode(source.getCountryCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setInsuredName(source.getInsuredName());
        dto.setVesselName(source.getVesselName());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public MarineLimit toEntity(MarineLimitDto dto) {
        MarineLimit entity = new MarineLimit();
        entity.setLimitNo(dto.getLimitNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setRemarks(dto.getRemarks());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVesselName(dto.getVesselName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Marine limit reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinAuthority(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinCapacity(int limitNo) {
        final int limit = 50;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinLimit(int limitNo) {
        final int limit = 250;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

    /**
     * Marine limit enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineLimitWithinTolerance(int limitNo) {
        final int limit = 20000;
        if (limitNo < 0) {
            return false;
        }
        return limitNo <= limit;
    }

}
