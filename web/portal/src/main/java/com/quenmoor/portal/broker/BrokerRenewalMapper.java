/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerRenewalMapper - generated from the policy administration domain model; maintained by hand since 2012-03-13.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates broker renewal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1998-01-06
 */
@Component
public class BrokerRenewalMapper {

    public BrokerRenewalDto toDto(BrokerRenewal source) {
        BrokerRenewalDto dto = new BrokerRenewalDto();
        dto.setRenewalNo(source.getRenewalNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setRemarks(source.getRemarks());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public BrokerRenewal toEntity(BrokerRenewalDto dto) {
        BrokerRenewal entity = new BrokerRenewal();
        entity.setRenewalNo(dto.getRenewalNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRemarks(dto.getRemarks());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Broker renewal validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRenewalWithinCapacity(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker renewal enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRenewalWithinTolerance(BigDecimal deductibleAmount) {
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
     * Broker renewal approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRenewalWithinTolerance2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker renewal re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRenewalWithinCapacity2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker renewal loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerRenewalWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
