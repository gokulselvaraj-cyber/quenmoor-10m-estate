/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRecoveryMapper - generated from the policy administration domain model; maintained by hand since 1994-02-13.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on marine recovery after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2009-07-02
 */
@Component
public class MarineRecoveryMapper {

    public MarineRecoveryDto toDto(MarineRecovery source) {
        MarineRecoveryDto dto = new MarineRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setRemarks(source.getRemarks());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public MarineRecovery toEntity(MarineRecoveryDto dto) {
        MarineRecovery entity = new MarineRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setRemarks(dto.getRemarks());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Marine recovery reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRecoveryWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine recovery allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRecoveryWithinCapacity(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine recovery allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRecoveryWithinAuthority(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine recovery reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRecoveryWithinAppetite(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Marine recovery posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRecoveryWithinAppetite2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
