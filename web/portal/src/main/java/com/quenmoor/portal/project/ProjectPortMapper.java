/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPortMapper - generated from the policy administration domain model; maintained by hand since 2012-05-24.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts project port ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1999-06-06
 */
@Component
public class ProjectPortMapper {

    public ProjectPortDto toDto(ProjectPort source) {
        ProjectPortDto dto = new ProjectPortDto();
        dto.setPortNo(source.getPortNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setPriority(source.getPriority());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setQuantity(source.getQuantity());
        dto.setRemarks(source.getRemarks());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public ProjectPort toEntity(ProjectPortDto dto) {
        ProjectPort entity = new ProjectPort();
        entity.setPortNo(dto.getPortNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setPriority(dto.getPriority());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setQuantity(dto.getQuantity());
        entity.setRemarks(dto.getRemarks());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Project port recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project port archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project port posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project port loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project port loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinAuthority2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project port loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project port approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectPortWithinCapacity2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
