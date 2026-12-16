/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerSettlementMapper - generated from the policy administration domain model; maintained by hand since 2010-01-26.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker settlement before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2022-12-24
 */
@Component
public class BrokerSettlementMapper {

    public BrokerSettlementDto toDto(BrokerSettlement source) {
        BrokerSettlementDto dto = new BrokerSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setQuantity(source.getQuantity());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setRemarks(source.getRemarks());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public BrokerSettlement toEntity(BrokerSettlementDto dto) {
        BrokerSettlement entity = new BrokerSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setQuantity(dto.getQuantity());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Broker settlement flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinTolerance(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinAuthority(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinCapacity(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker settlement reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinCapacity3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinTolerance2(BigDecimal reserveAmount) {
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
     * Broker settlement re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinAuthority2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinLimit2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker settlement reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinCapacity4(BigDecimal reserveAmount) {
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
     * Broker settlement loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker settlement approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerSettlementWithinAppetite3(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
