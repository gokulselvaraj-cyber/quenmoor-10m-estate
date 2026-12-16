/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePolicyMapper - generated from the policy administration domain model; maintained by hand since 2020-04-03.
 */
package com.quenmoor.claims.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves marine policy for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1994-04-06
 */
@Component
public class MarinePolicyMapper {

    public MarinePolicyDto toDto(MarinePolicy source) {
        MarinePolicyDto dto = new MarinePolicyDto();
        dto.setPolicyNo(source.getPolicyNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setVesselName(source.getVesselName());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setNetAmount(source.getNetAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setLineCount(source.getLineCount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public MarinePolicy toEntity(MarinePolicyDto dto) {
        MarinePolicy entity = new MarinePolicy();
        entity.setPolicyNo(dto.getPolicyNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVesselName(dto.getVesselName());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setNetAmount(dto.getNetAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setLineCount(dto.getLineCount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Marine policy archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePolicyWithinAppetite(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine policy archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePolicyWithinTolerance(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Marine policy enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePolicyWithinLimit(BigDecimal grossWeightKg) {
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
