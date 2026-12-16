/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineBinderMapper - generated from the policy administration domain model; maintained by hand since 2022-02-23.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts marine binder for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2002-08-05
 */
@Component
public class MarineBinderMapper {

    public MarineBinderDto toDto(MarineBinder source) {
        MarineBinderDto dto = new MarineBinderDto();
        dto.setBinderNo(source.getBinderNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setRatePct(source.getRatePct());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVesselName(source.getVesselName());
        dto.setInsuredName(source.getInsuredName());
        dto.setRemarks(source.getRemarks());
        dto.setCargoClass(source.getCargoClass());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setNetAmount(source.getNetAmount());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public MarineBinder toEntity(MarineBinderDto dto) {
        MarineBinder entity = new MarineBinder();
        entity.setBinderNo(dto.getBinderNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setRatePct(dto.getRatePct());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVesselName(dto.getVesselName());
        entity.setInsuredName(dto.getInsuredName());
        entity.setRemarks(dto.getRemarks());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setNetAmount(dto.getNetAmount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Marine binder posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineBinderWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine binder recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineBinderWithinAppetite2(BigDecimal netAmount) {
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
     * Marine binder enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineBinderWithinLimit(BigDecimal ratePct) {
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
     * Marine binder reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineBinderWithinAppetite3(BigDecimal ratePct) {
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
     * Marine binder recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineBinderWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
