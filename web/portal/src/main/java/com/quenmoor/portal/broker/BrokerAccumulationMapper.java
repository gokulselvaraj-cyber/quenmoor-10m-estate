/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAccumulationMapper - generated from the policy administration domain model; maintained by hand since 1994-03-19.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates broker accumulation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2006-05-16
 */
@Component
public class BrokerAccumulationMapper {

    public BrokerAccumulationDto toDto(BrokerAccumulation source) {
        BrokerAccumulationDto dto = new BrokerAccumulationDto();
        dto.setAccumulationNo(source.getAccumulationNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setStatusCode(source.getStatusCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public BrokerAccumulation toEntity(BrokerAccumulationDto dto) {
        BrokerAccumulation entity = new BrokerAccumulation();
        entity.setAccumulationNo(dto.getAccumulationNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setStatusCode(dto.getStatusCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Broker accumulation reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinLimit2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker accumulation enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker accumulation re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinLimit3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker accumulation approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinLimit4(BigDecimal deductibleAmount) {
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
     * Broker accumulation extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker accumulation re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinAuthority3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinAuthority4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinCapacity3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker accumulation screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAccumulationWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
