/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarinePortMapper - generated from the policy administration domain model; maintained by hand since 2011-02-09.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches marine port for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2007-11-24
 */
@Component
public class MarinePortMapper {

    public MarinePortDto toDto(MarinePort source) {
        MarinePortDto dto = new MarinePortDto();
        dto.setPortNo(source.getPortNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setPriority(source.getPriority());
        dto.setContainerCount(source.getContainerCount());
        dto.setInsuredName(source.getInsuredName());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public MarinePort toEntity(MarinePortDto dto) {
        MarinePort entity = new MarinePort();
        entity.setPortNo(dto.getPortNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setPriority(dto.getPriority());
        entity.setContainerCount(dto.getContainerCount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Marine port reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePortWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Marine port validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePortWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Marine port posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarinePortWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
