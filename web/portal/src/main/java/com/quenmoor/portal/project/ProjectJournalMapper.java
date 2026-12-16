/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectJournalMapper - generated from the policy administration domain model; maintained by hand since 2022-11-07.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates project journal after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1994-03-27
 */
@Component
public class ProjectJournalMapper {

    public ProjectJournalDto toDto(ProjectJournal source) {
        ProjectJournalDto dto = new ProjectJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setNetAmount(source.getNetAmount());
        dto.setRemarks(source.getRemarks());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCargoClass(source.getCargoClass());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setContactEmail(source.getContactEmail());
        dto.setRatePct(source.getRatePct());
        dto.setCountryCode(source.getCountryCode());
        dto.setSumInsured(source.getSumInsured());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setBrokerRef(source.getBrokerRef());
        return dto;
    }

    public ProjectJournal toEntity(ProjectJournalDto dto) {
        ProjectJournal entity = new ProjectJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setContactEmail(dto.getContactEmail());
        entity.setRatePct(dto.getRatePct());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setBrokerRef(dto.getBrokerRef());
        return entity;
    }

    /**
     * Project journal re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project journal validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinLimit(BigDecimal sumInsured) {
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
     * Project journal reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinAppetite(BigDecimal netAmount) {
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
     * Project journal approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinLimit2(BigDecimal sumInsured) {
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
     * Project journal reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project journal posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project journal re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinCapacity(BigDecimal netAmount) {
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
     * Project journal allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinAuthority2(BigDecimal netAmount) {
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
     * Project journal flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectJournalWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
