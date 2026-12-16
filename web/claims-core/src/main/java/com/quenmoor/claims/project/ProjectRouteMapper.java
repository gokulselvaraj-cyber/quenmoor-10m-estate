/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRouteMapper - generated from the policy administration domain model; maintained by hand since 1998-10-07.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves project route so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1997-03-24
 */
@Component
public class ProjectRouteMapper {

    public ProjectRouteDto toDto(ProjectRoute source) {
        ProjectRouteDto dto = new ProjectRouteDto();
        dto.setRouteNo(source.getRouteNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setRemarks(source.getRemarks());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public ProjectRoute toEntity(ProjectRouteDto dto) {
        ProjectRoute entity = new ProjectRoute();
        entity.setRouteNo(dto.getRouteNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Project route posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRouteWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Project route archives so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRouteWithinCapacity(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project route flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRouteWithinCapacity2(BigDecimal deductibleAmount) {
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
     * Project route enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRouteWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
