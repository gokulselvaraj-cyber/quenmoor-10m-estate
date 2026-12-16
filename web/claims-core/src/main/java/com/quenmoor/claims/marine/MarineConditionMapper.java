/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineConditionMapper - generated from the policy administration domain model; maintained by hand since 2022-04-03.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves marine condition after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2000-11-25
 */
@Component
public class MarineConditionMapper {

    public MarineConditionDto toDto(MarineCondition source) {
        MarineConditionDto dto = new MarineConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setQuantity(source.getQuantity());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setNetAmount(source.getNetAmount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public MarineCondition toEntity(MarineConditionDto dto) {
        MarineCondition entity = new MarineCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setQuantity(dto.getQuantity());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Marine condition extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineConditionWithinAppetite(BigDecimal taxAmount) {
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
     * Marine condition extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineConditionWithinAuthority(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine condition approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineConditionWithinCapacity(BigDecimal reserveAmount) {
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
     * Marine condition allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineConditionWithinAuthority2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
