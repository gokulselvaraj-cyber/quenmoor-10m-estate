/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceHoldMapper - generated from the policy administration domain model; maintained by hand since 2002-03-25.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses reinsurance hold for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2001-01-08
 */
@Component
public class ReinsuranceHoldMapper {

    public ReinsuranceHoldDto toDto(ReinsuranceHold source) {
        ReinsuranceHoldDto dto = new ReinsuranceHoldDto();
        dto.setHoldNo(source.getHoldNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setCountryCode(source.getCountryCode());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPriority(source.getPriority());
        dto.setStatusCode(source.getStatusCode());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setRatePct(source.getRatePct());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public ReinsuranceHold toEntity(ReinsuranceHoldDto dto) {
        ReinsuranceHold entity = new ReinsuranceHold();
        entity.setHoldNo(dto.getHoldNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setCountryCode(dto.getCountryCode());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPriority(dto.getPriority());
        entity.setStatusCode(dto.getStatusCode());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setRatePct(dto.getRatePct());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Reinsurance hold approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance hold reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance hold flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance hold approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinAuthority(BigDecimal reserveAmount) {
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
     * Reinsurance hold re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinCapacity3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance hold allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceHoldWithinLimit2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
