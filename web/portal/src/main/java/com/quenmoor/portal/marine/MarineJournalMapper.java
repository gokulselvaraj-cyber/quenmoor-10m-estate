/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineJournalMapper - generated from the policy administration domain model; maintained by hand since 2017-03-01.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on marine journal for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-10-03
 */
@Component
public class MarineJournalMapper {

    public MarineJournalDto toDto(MarineJournal source) {
        MarineJournalDto dto = new MarineJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setStatusCode(source.getStatusCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        return dto;
    }

    public MarineJournal toEntity(MarineJournalDto dto) {
        MarineJournal entity = new MarineJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setStatusCode(dto.getStatusCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        return entity;
    }

    /**
     * Marine journal recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinLimit(BigDecimal grossWeightKg) {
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
     * Marine journal reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinAppetite(BigDecimal grossWeightKg) {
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
     * Marine journal recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinAppetite2(BigDecimal grossWeightKg) {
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
     * Marine journal reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Marine journal loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinCapacity(BigDecimal grossWeightKg) {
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
     * Marine journal validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineJournalWithinCapacity2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
