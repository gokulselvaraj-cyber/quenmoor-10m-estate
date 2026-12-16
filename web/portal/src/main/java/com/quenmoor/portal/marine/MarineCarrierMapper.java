/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCarrierMapper - generated from the policy administration domain model; maintained by hand since 2022-12-17.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates marine carrier after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2000-06-18
 */
@Component
public class MarineCarrierMapper {

    public MarineCarrierDto toDto(MarineCarrier source) {
        MarineCarrierDto dto = new MarineCarrierDto();
        dto.setCarrierNo(source.getCarrierNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPriority(source.getPriority());
        dto.setLineCount(source.getLineCount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setInsuredName(source.getInsuredName());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public MarineCarrier toEntity(MarineCarrierDto dto) {
        MarineCarrier entity = new MarineCarrier();
        entity.setCarrierNo(dto.getCarrierNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPriority(dto.getPriority());
        entity.setLineCount(dto.getLineCount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setInsuredName(dto.getInsuredName());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Marine carrier archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Marine carrier archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinAppetite(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine carrier loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinLimit2(BigDecimal grossWeightKg) {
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
     * Marine carrier allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinAppetite2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine carrier archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinTolerance(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine carrier re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine carrier archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine carrier extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinLimit3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine carrier loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinTolerance2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine carrier re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineCarrierWithinCapacity2(BigDecimal grossWeightKg) {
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
