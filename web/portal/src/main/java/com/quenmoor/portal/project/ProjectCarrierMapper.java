/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCarrierMapper - generated from the policy administration domain model; maintained by hand since 2008-07-23.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on project carrier so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1997-10-05
 */
@Component
public class ProjectCarrierMapper {

    public ProjectCarrierDto toDto(ProjectCarrier source) {
        ProjectCarrierDto dto = new ProjectCarrierDto();
        dto.setCarrierNo(source.getCarrierNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPriority(source.getPriority());
        dto.setInsuredName(source.getInsuredName());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        return dto;
    }

    public ProjectCarrier toEntity(ProjectCarrierDto dto) {
        ProjectCarrier entity = new ProjectCarrier();
        entity.setCarrierNo(dto.getCarrierNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPriority(dto.getPriority());
        entity.setInsuredName(dto.getInsuredName());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        return entity;
    }

    /**
     * Project carrier posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCarrierWithinCapacity(BigDecimal grossWeightKg) {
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
     * Project carrier reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCarrierWithinTolerance(BigDecimal grossWeightKg) {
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
     * Project carrier flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCarrierWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Project carrier loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCarrierWithinCapacity2(BigDecimal grossWeightKg) {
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
