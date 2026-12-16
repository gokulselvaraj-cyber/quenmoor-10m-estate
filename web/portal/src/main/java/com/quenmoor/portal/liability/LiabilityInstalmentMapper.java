/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityInstalmentMapper - generated from the policy administration domain model; maintained by hand since 1998-04-15.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses liability instalment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2003-08-19
 */
@Component
public class LiabilityInstalmentMapper {

    public LiabilityInstalmentDto toDto(LiabilityInstalment source) {
        LiabilityInstalmentDto dto = new LiabilityInstalmentDto();
        dto.setInstalmentNo(source.getInstalmentNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setRemarks(source.getRemarks());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        return dto;
    }

    public LiabilityInstalment toEntity(LiabilityInstalmentDto dto) {
        LiabilityInstalment entity = new LiabilityInstalment();
        entity.setInstalmentNo(dto.getInstalmentNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setRemarks(dto.getRemarks());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        return entity;
    }

    /**
     * Liability instalment reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinTolerance(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability instalment allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinAppetite(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability instalment screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability instalment posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinCapacity(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability instalment archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinTolerance2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability instalment re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Liability instalment reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinLimit(BigDecimal deductibleAmount) {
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
     * Liability instalment validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityInstalmentWithinAuthority2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
