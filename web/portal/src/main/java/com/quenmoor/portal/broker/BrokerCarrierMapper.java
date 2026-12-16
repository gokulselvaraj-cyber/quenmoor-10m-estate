/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCarrierMapper - generated from the policy administration domain model; maintained by hand since 1995-03-17.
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
 * Component that recalculates broker carrier after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2014-06-01
 */
@Component
public class BrokerCarrierMapper {

    public BrokerCarrierDto toDto(BrokerCarrier source) {
        BrokerCarrierDto dto = new BrokerCarrierDto();
        dto.setCarrierNo(source.getCarrierNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setVesselName(source.getVesselName());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public BrokerCarrier toEntity(BrokerCarrierDto dto) {
        BrokerCarrier entity = new BrokerCarrier();
        entity.setCarrierNo(dto.getCarrierNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setVesselName(dto.getVesselName());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Broker carrier screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinTolerance(BigDecimal deductibleAmount) {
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
     * Broker carrier approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinCapacity(BigDecimal deductibleAmount) {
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
     * Broker carrier loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinTolerance2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker carrier screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker carrier approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinTolerance3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker carrier loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCarrierWithinAppetite2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
