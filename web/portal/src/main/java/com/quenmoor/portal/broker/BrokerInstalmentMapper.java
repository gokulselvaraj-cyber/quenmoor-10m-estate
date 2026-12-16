/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInstalmentMapper - generated from the policy administration domain model; maintained by hand since 2005-03-16.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates broker instalment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-07-23
 */
@Component
public class BrokerInstalmentMapper {

    public BrokerInstalmentDto toDto(BrokerInstalment source) {
        BrokerInstalmentDto dto = new BrokerInstalmentDto();
        dto.setInstalmentNo(source.getInstalmentNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setQuantity(source.getQuantity());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setRatePct(source.getRatePct());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setLineCount(source.getLineCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public BrokerInstalment toEntity(BrokerInstalmentDto dto) {
        BrokerInstalment entity = new BrokerInstalment();
        entity.setInstalmentNo(dto.getInstalmentNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setQuantity(dto.getQuantity());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setRatePct(dto.getRatePct());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setLineCount(dto.getLineCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Broker instalment reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker instalment re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker instalment approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker instalment enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinTolerance3(BigDecimal grossAmount) {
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
     * Broker instalment reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinAppetite(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker instalment archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker instalment archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinLimit2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker instalment recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerInstalmentWithinLimit3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
