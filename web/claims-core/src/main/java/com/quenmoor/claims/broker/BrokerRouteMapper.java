/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRouteMapper - generated from the policy administration domain model; maintained by hand since 2022-03-01.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts broker route when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2003-08-11
 */
@Component
public class BrokerRouteMapper {

    public BrokerRouteDto toDto(BrokerRoute source) {
        BrokerRouteDto dto = new BrokerRouteDto();
        dto.setRouteNo(source.getRouteNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLineCount(source.getLineCount());
        dto.setCargoClass(source.getCargoClass());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setPerilCode(source.getPerilCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setContactEmail(source.getContactEmail());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setRemarks(source.getRemarks());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPriority(source.getPriority());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public BrokerRoute toEntity(BrokerRouteDto dto) {
        BrokerRoute entity = new BrokerRoute();
        entity.setRouteNo(dto.getRouteNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLineCount(dto.getLineCount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setPerilCode(dto.getPerilCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setContactEmail(dto.getContactEmail());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setRemarks(dto.getRemarks());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPriority(dto.getPriority());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Broker route flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker route allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker route reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinCapacity(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker route reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker route extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinAuthority(BigDecimal netAmount) {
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
     * Broker route flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinAuthority2(BigDecimal netAmount) {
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
     * Broker route enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinAuthority3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker route flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinLimit3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker route approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRouteWithinLimit4(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
