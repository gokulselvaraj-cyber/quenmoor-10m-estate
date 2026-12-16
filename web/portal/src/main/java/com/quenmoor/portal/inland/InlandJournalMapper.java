/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandJournalMapper - generated from the policy administration domain model; maintained by hand since 1998-09-23.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags inland journal after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1996-03-08
 */
@Component
public class InlandJournalMapper {

    public InlandJournalDto toDto(InlandJournal source) {
        InlandJournalDto dto = new InlandJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setNetAmount(source.getNetAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setLineCount(source.getLineCount());
        dto.setLienFlag(source.getLienFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        return dto;
    }

    public InlandJournal toEntity(InlandJournalDto dto) {
        InlandJournal entity = new InlandJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setNetAmount(dto.getNetAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setLineCount(dto.getLineCount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        return entity;
    }

    /**
     * Inland journal flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinTolerance(BigDecimal netAmount) {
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
     * Inland journal archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinLimit(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland journal archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinCapacity(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland journal reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinTolerance2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland journal loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinAuthority(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland journal reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandJournalWithinAppetite(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
