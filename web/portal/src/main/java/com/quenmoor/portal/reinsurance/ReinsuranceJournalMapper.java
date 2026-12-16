/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceJournalMapper - generated from the policy administration domain model; maintained by hand since 2008-05-13.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts reinsurance journal when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1995-08-13
 */
@Component
public class ReinsuranceJournalMapper {

    public ReinsuranceJournalDto toDto(ReinsuranceJournal source) {
        ReinsuranceJournalDto dto = new ReinsuranceJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public ReinsuranceJournal toEntity(ReinsuranceJournalDto dto) {
        ReinsuranceJournal entity = new ReinsuranceJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Reinsurance journal re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinAuthority(BigDecimal deductibleAmount) {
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
     * Reinsurance journal flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinAppetite(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance journal posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance journal validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinAppetite2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance journal validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance journal recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceJournalWithinCapacity2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
