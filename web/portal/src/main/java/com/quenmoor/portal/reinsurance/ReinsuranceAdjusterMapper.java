/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAdjusterMapper - generated from the policy administration domain model; maintained by hand since 2017-04-03.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates reinsurance adjuster before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-10-07
 */
@Component
public class ReinsuranceAdjusterMapper {

    public ReinsuranceAdjusterDto toDto(ReinsuranceAdjuster source) {
        ReinsuranceAdjusterDto dto = new ReinsuranceAdjusterDto();
        dto.setAdjusterNo(source.getAdjusterNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLineCount(source.getLineCount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setRatePct(source.getRatePct());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        return dto;
    }

    public ReinsuranceAdjuster toEntity(ReinsuranceAdjusterDto dto) {
        ReinsuranceAdjuster entity = new ReinsuranceAdjuster();
        entity.setAdjusterNo(dto.getAdjusterNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLineCount(dto.getLineCount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setRatePct(dto.getRatePct());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        return entity;
    }

    /**
     * Reinsurance adjuster extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAdjusterWithinTolerance(BigDecimal ratePct) {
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
     * Reinsurance adjuster archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAdjusterWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance adjuster enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAdjusterWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance adjuster screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceAdjusterWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
