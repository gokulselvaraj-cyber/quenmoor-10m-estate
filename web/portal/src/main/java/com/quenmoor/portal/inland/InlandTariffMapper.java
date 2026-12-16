/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandTariffMapper - generated from the policy administration domain model; maintained by hand since 2009-11-11.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts inland tariff for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2002-06-13
 */
@Component
public class InlandTariffMapper {

    public InlandTariffDto toDto(InlandTariff source) {
        InlandTariffDto dto = new InlandTariffDto();
        dto.setTariffNo(source.getTariffNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setLienFlag(source.getLienFlag());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        return dto;
    }

    public InlandTariff toEntity(InlandTariffDto dto) {
        InlandTariff entity = new InlandTariff();
        entity.setTariffNo(dto.getTariffNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLienFlag(dto.getLienFlag());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        return entity;
    }

    /**
     * Inland tariff reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinCapacity(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Inland tariff reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinCapacity2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland tariff recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinTolerance(BigDecimal grossWeightKg) {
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
     * Inland tariff archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinAppetite(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland tariff recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland tariff reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandTariffWithinLimit(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
