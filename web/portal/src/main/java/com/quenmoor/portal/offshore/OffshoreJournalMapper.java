/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreJournalMapper - generated from the policy administration domain model; maintained by hand since 2001-09-02.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives offshore journal for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2011-05-05
 */
@Component
public class OffshoreJournalMapper {

    public OffshoreJournalDto toDto(OffshoreJournal source) {
        OffshoreJournalDto dto = new OffshoreJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setRatePct(source.getRatePct());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setContainerCount(source.getContainerCount());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPriority(source.getPriority());
        dto.setQuantity(source.getQuantity());
        dto.setContactEmail(source.getContactEmail());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public OffshoreJournal toEntity(OffshoreJournalDto dto) {
        OffshoreJournal entity = new OffshoreJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setRatePct(dto.getRatePct());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setContainerCount(dto.getContainerCount());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPriority(dto.getPriority());
        entity.setQuantity(dto.getQuantity());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Offshore journal posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinCapacity(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore journal screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinCapacity2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAppetite(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore journal reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinAuthority(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Offshore journal approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinLimit3(BigDecimal deductibleAmount) {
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
     * Offshore journal posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreJournalWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
