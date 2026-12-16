/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetQuoteMapper - generated from the policy administration domain model; maintained by hand since 1998-02-22.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates fleet quote before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-10-03
 */
@Component
public class FleetQuoteMapper {

    public FleetQuoteDto toDto(FleetQuote source) {
        FleetQuoteDto dto = new FleetQuoteDto();
        dto.setQuoteNo(source.getQuoteNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setLineCount(source.getLineCount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setLienFlag(source.getLienFlag());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public FleetQuote toEntity(FleetQuoteDto dto) {
        FleetQuote entity = new FleetQuote();
        entity.setQuoteNo(dto.getQuoteNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setLineCount(dto.getLineCount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setLienFlag(dto.getLienFlag());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Fleet quote approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet quote archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet quote re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinCapacity2(BigDecimal taxAmount) {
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
     * Fleet quote reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinTolerance(BigDecimal grossWeightKg) {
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
     * Fleet quote re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinCapacity3(BigDecimal grossWeightKg) {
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
     * Fleet quote screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetQuoteWithinAppetite(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
