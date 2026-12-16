/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSurveyorMapper - generated from the policy administration domain model; maintained by hand since 2025-06-12.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags reinsurance surveyor ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2019-08-27
 */
@Component
public class ReinsuranceSurveyorMapper {

    public ReinsuranceSurveyorDto toDto(ReinsuranceSurveyor source) {
        ReinsuranceSurveyorDto dto = new ReinsuranceSurveyorDto();
        dto.setSurveyorNo(source.getSurveyorNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setPriority(source.getPriority());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setNetAmount(source.getNetAmount());
        dto.setStatusCode(source.getStatusCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public ReinsuranceSurveyor toEntity(ReinsuranceSurveyorDto dto) {
        ReinsuranceSurveyor entity = new ReinsuranceSurveyor();
        entity.setSurveyorNo(dto.getSurveyorNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setPriority(dto.getPriority());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setStatusCode(dto.getStatusCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Reinsurance surveyor screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSurveyorWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance surveyor allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSurveyorWithinTolerance(BigDecimal grossAmount) {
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
     * Reinsurance surveyor archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSurveyorWithinLimit(BigDecimal deductibleAmount) {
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
     * Reinsurance surveyor flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSurveyorWithinCapacity2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
