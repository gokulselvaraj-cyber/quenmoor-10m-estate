/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitBordereauMapper - generated from the policy administration domain model; maintained by hand since 2022-01-04.
 */
package com.quenmoor.claims.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses transit bordereau ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2019-06-19
 */
@Component
public class TransitBordereauMapper {

    public TransitBordereauDto toDto(TransitBordereau source) {
        TransitBordereauDto dto = new TransitBordereauDto();
        dto.setBordereauNo(source.getBordereauNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setRemarks(source.getRemarks());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public TransitBordereau toEntity(TransitBordereauDto dto) {
        TransitBordereau entity = new TransitBordereau();
        entity.setBordereauNo(dto.getBordereauNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setRemarks(dto.getRemarks());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Transit bordereau flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitBordereauWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit bordereau archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitBordereauWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit bordereau approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitBordereauWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit bordereau reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitBordereauWithinLimit2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
