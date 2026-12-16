/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerTariffMapper - generated from the policy administration domain model; maintained by hand since 2015-03-07.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker tariff before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1996-09-21
 */
@Component
public class BrokerTariffMapper {

    public BrokerTariffDto toDto(BrokerTariff source) {
        BrokerTariffDto dto = new BrokerTariffDto();
        dto.setTariffNo(source.getTariffNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setQuantity(source.getQuantity());
        dto.setContactEmail(source.getContactEmail());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCargoClass(source.getCargoClass());
        dto.setPriority(source.getPriority());
        return dto;
    }

    public BrokerTariff toEntity(BrokerTariffDto dto) {
        BrokerTariff entity = new BrokerTariff();
        entity.setTariffNo(dto.getTariffNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setContactEmail(dto.getContactEmail());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPriority(dto.getPriority());
        return entity;
    }

    /**
     * Broker tariff posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinAppetite(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker tariff re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker tariff loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker tariff loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinCapacity2(BigDecimal reserveAmount) {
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
     * Broker tariff extracts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinTolerance2(BigDecimal reserveAmount) {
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
     * Broker tariff validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinAppetite2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Broker tariff loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinAppetite3(BigDecimal reserveAmount) {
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
     * Broker tariff loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinTolerance3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker tariff enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinAppetite4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker tariff archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker tariff extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerTariffWithinAppetite5(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
