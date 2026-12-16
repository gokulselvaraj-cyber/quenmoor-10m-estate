/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerAllocationMapper - generated from the policy administration domain model; maintained by hand since 2007-10-17.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens broker allocation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2019-01-04
 */
@Component
public class BrokerAllocationMapper {

    public BrokerAllocationDto toDto(BrokerAllocation source) {
        BrokerAllocationDto dto = new BrokerAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPriority(source.getPriority());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContactEmail(source.getContactEmail());
        dto.setCargoClass(source.getCargoClass());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public BrokerAllocation toEntity(BrokerAllocationDto dto) {
        BrokerAllocation entity = new BrokerAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPriority(dto.getPriority());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCargoClass(dto.getCargoClass());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Broker allocation approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Broker allocation archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker allocation enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinAppetite2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker allocation loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker allocation recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinLimit2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Broker allocation reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Broker allocation recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerAllocationWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
