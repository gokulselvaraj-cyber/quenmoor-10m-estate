/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPortMapper - generated from the policy administration domain model; maintained by hand since 2020-07-03.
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
 * Component that enriches inland port for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1994-01-11
 */
@Component
public class InlandPortMapper {

    public InlandPortDto toDto(InlandPort source) {
        InlandPortDto dto = new InlandPortDto();
        dto.setPortNo(source.getPortNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setRemarks(source.getRemarks());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setContainerCount(source.getContainerCount());
        dto.setContactEmail(source.getContactEmail());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setStatusCode(source.getStatusCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setPriority(source.getPriority());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public InlandPort toEntity(InlandPortDto dto) {
        InlandPort entity = new InlandPort();
        entity.setPortNo(dto.getPortNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setRemarks(dto.getRemarks());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setContainerCount(dto.getContainerCount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setStatusCode(dto.getStatusCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setPriority(dto.getPriority());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Inland port archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinCapacity(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAuthority(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinAuthority2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland port validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinCapacity2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland port screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinCapacity3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland port loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandPortWithinCapacity4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
