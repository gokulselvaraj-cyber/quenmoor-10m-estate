/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerJournalMapper - generated from the policy administration domain model; maintained by hand since 2003-07-26.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker journal ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1994-07-26
 */
@Component
public class BrokerJournalMapper {

    public BrokerJournalDto toDto(BrokerJournal source) {
        BrokerJournalDto dto = new BrokerJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setLienFlag(source.getLienFlag());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setContainerCount(source.getContainerCount());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public BrokerJournal toEntity(BrokerJournalDto dto) {
        BrokerJournal entity = new BrokerJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setLienFlag(dto.getLienFlag());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setContainerCount(dto.getContainerCount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Broker journal reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerJournalWithinAuthority(BigDecimal reserveAmount) {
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
     * Broker journal extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerJournalWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker journal reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerJournalWithinCapacity(BigDecimal reserveAmount) {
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
     * Broker journal screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerJournalWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
