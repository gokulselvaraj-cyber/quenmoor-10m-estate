/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRouteMapper - generated from the policy administration domain model; maintained by hand since 2024-09-12.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland route for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2004-08-21
 */
@Component
public class InlandRouteMapper {

    public InlandRouteDto toDto(InlandRoute source) {
        InlandRouteDto dto = new InlandRouteDto();
        dto.setRouteNo(source.getRouteNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setRemarks(source.getRemarks());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCountryCode(source.getCountryCode());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCargoClass(source.getCargoClass());
        dto.setQuantity(source.getQuantity());
        dto.setStatusCode(source.getStatusCode());
        return dto;
    }

    public InlandRoute toEntity(InlandRouteDto dto) {
        InlandRoute entity = new InlandRoute();
        entity.setRouteNo(dto.getRouteNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCountryCode(dto.getCountryCode());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCargoClass(dto.getCargoClass());
        entity.setQuantity(dto.getQuantity());
        entity.setStatusCode(dto.getStatusCode());
        return entity;
    }

    /**
     * Inland route posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAuthority(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinCapacity(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinTolerance(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinLimit2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland route loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Inland route reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRouteWithinAppetite4(BigDecimal grossAmount) {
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
