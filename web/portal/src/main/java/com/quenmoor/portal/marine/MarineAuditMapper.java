/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineAuditMapper - generated from the policy administration domain model; maintained by hand since 2013-10-02.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles marine audit for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2023-03-21
 */
@Component
public class MarineAuditMapper {

    public MarineAuditDto toDto(MarineAudit source) {
        MarineAuditDto dto = new MarineAuditDto();
        dto.setAuditNo(source.getAuditNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setPriority(source.getPriority());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setReserveAmount(source.getReserveAmount());
        return dto;
    }

    public MarineAudit toEntity(MarineAuditDto dto) {
        MarineAudit entity = new MarineAudit();
        entity.setAuditNo(dto.getAuditNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setPriority(dto.getPriority());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setReserveAmount(dto.getReserveAmount());
        return entity;
    }

    /**
     * Marine audit extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAuditWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine audit loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAuditWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine audit loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAuditWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine audit flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineAuditWithinAppetite3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
