/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandHoldMapper - generated from the policy administration domain model; maintained by hand since 1997-03-23.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses inland hold after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2023-01-09
 */
@Component
public class InlandHoldMapper {

    public InlandHoldDto toDto(InlandHold source) {
        InlandHoldDto dto = new InlandHoldDto();
        dto.setHoldNo(source.getHoldNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setNetAmount(source.getNetAmount());
        dto.setRemarks(source.getRemarks());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public InlandHold toEntity(InlandHoldDto dto) {
        InlandHold entity = new InlandHold();
        entity.setHoldNo(dto.getHoldNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setNetAmount(dto.getNetAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Inland hold allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandHoldWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland hold extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandHoldWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Inland hold flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandHoldWithinAuthority3(BigDecimal deductibleAmount) {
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
