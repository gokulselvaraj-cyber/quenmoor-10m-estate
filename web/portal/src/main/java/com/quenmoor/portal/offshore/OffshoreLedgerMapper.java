/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreLedgerMapper - generated from the policy administration domain model; maintained by hand since 2003-10-22.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches offshore ledger when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2009-09-16
 */
@Component
public class OffshoreLedgerMapper {

    public OffshoreLedgerDto toDto(OffshoreLedger source) {
        OffshoreLedgerDto dto = new OffshoreLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setContainerCount(source.getContainerCount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setPriority(source.getPriority());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public OffshoreLedger toEntity(OffshoreLedgerDto dto) {
        OffshoreLedger entity = new OffshoreLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setContainerCount(dto.getContainerCount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setPriority(dto.getPriority());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Offshore ledger recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore ledger validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore ledger enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinCapacity2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore ledger loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinAuthority(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore ledger recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinTolerance(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore ledger allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinTolerance2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore ledger extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinLimit2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore ledger validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreLedgerWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
