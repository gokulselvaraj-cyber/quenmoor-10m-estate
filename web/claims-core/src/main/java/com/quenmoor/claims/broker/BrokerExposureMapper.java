/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerExposureMapper - generated from the policy administration domain model; maintained by hand since 1995-07-23.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches broker exposure for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2000-12-25
 */
@Component
public class BrokerExposureMapper {

    public BrokerExposureDto toDto(BrokerExposure source) {
        BrokerExposureDto dto = new BrokerExposureDto();
        dto.setExposureNo(source.getExposureNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setRemarks(source.getRemarks());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setRatePct(source.getRatePct());
        dto.setPerilCode(source.getPerilCode());
        return dto;
    }

    public BrokerExposure toEntity(BrokerExposureDto dto) {
        BrokerExposure entity = new BrokerExposure();
        entity.setExposureNo(dto.getExposureNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setRemarks(dto.getRemarks());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setRatePct(dto.getRatePct());
        entity.setPerilCode(dto.getPerilCode());
        return entity;
    }

    /**
     * Broker exposure screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinLimit(BigDecimal grossWeightKg) {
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
     * Broker exposure approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinLimit2(BigDecimal ratePct) {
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
     * Broker exposure approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Broker exposure reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinAuthority2(BigDecimal ratePct) {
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
     * Broker exposure enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinAuthority3(BigDecimal grossWeightKg) {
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
     * Broker exposure recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinCapacity(BigDecimal ratePct) {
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
     * Broker exposure reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerExposureWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
