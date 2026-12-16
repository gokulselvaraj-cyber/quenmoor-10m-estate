/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullSurveyorMapper - generated from the policy administration domain model; maintained by hand since 2005-03-22.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull surveyor for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-05-15
 */
@Component
public class HullSurveyorMapper {

    public HullSurveyorDto toDto(HullSurveyor source) {
        HullSurveyorDto dto = new HullSurveyorDto();
        dto.setSurveyorNo(source.getSurveyorNo());
        dto.setHullRef(source.getHullRef());
        dto.setRemarks(source.getRemarks());
        dto.setLienFlag(source.getLienFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setSumInsured(source.getSumInsured());
        dto.setQuantity(source.getQuantity());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public HullSurveyor toEntity(HullSurveyorDto dto) {
        HullSurveyor entity = new HullSurveyor();
        entity.setSurveyorNo(dto.getSurveyorNo());
        entity.setHullRef(dto.getHullRef());
        entity.setRemarks(dto.getRemarks());
        entity.setLienFlag(dto.getLienFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setSumInsured(dto.getSumInsured());
        entity.setQuantity(dto.getQuantity());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Hull surveyor archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSurveyorWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull surveyor allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSurveyorWithinCapacity(BigDecimal grossAmount) {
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
     * Hull surveyor recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSurveyorWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull surveyor loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSurveyorWithinAuthority2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Hull surveyor validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullSurveyorWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
