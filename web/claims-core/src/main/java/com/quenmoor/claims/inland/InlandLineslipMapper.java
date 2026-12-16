/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandLineslipMapper - generated from the policy administration domain model; maintained by hand since 2016-12-21.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens inland lineslip when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2023-01-13
 */
@Component
public class InlandLineslipMapper {

    public InlandLineslipDto toDto(InlandLineslip source) {
        InlandLineslipDto dto = new InlandLineslipDto();
        dto.setLineslipNo(source.getLineslipNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setPriority(source.getPriority());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setLineCount(source.getLineCount());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public InlandLineslip toEntity(InlandLineslipDto dto) {
        InlandLineslip entity = new InlandLineslip();
        entity.setLineslipNo(dto.getLineslipNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setPriority(dto.getPriority());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Inland lineslip approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinAuthority(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland lineslip flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinAuthority2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland lineslip enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinTolerance(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland lineslip loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinAppetite(BigDecimal netAmount) {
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
     * Inland lineslip flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland lineslip reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandLineslipWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
