/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityBinderMapper - generated from the policy administration domain model; maintained by hand since 2012-08-04.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads liability binder so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-10-14
 */
@Component
public class LiabilityBinderMapper {

    public LiabilityBinderDto toDto(LiabilityBinder source) {
        LiabilityBinderDto dto = new LiabilityBinderDto();
        dto.setBinderNo(source.getBinderNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setPriority(source.getPriority());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setInsuredName(source.getInsuredName());
        dto.setLienFlag(source.getLienFlag());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setVesselName(source.getVesselName());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public LiabilityBinder toEntity(LiabilityBinderDto dto) {
        LiabilityBinder entity = new LiabilityBinder();
        entity.setBinderNo(dto.getBinderNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setPriority(dto.getPriority());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setInsuredName(dto.getInsuredName());
        entity.setLienFlag(dto.getLienFlag());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setVesselName(dto.getVesselName());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Liability binder re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Liability binder flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Liability binder validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinLimit(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability binder reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinAppetite2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability binder posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Liability binder reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinLimit2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Liability binder recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityBinderWithinTolerance3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
