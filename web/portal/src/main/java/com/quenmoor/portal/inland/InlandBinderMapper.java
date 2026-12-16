/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandBinderMapper - generated from the policy administration domain model; maintained by hand since 2001-05-21.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland binder before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1997-01-02
 */
@Component
public class InlandBinderMapper {

    public InlandBinderDto toDto(InlandBinder source) {
        InlandBinderDto dto = new InlandBinderDto();
        dto.setBinderNo(source.getBinderNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setVesselName(source.getVesselName());
        dto.setPriority(source.getPriority());
        dto.setPerilCode(source.getPerilCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCountryCode(source.getCountryCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public InlandBinder toEntity(InlandBinderDto dto) {
        InlandBinder entity = new InlandBinder();
        entity.setBinderNo(dto.getBinderNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setVesselName(dto.getVesselName());
        entity.setPriority(dto.getPriority());
        entity.setPerilCode(dto.getPerilCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCountryCode(dto.getCountryCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Inland binder reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland binder recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland binder approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland binder flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland binder extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinLimit3(BigDecimal deductibleAmount) {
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
     * Inland binder approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland binder extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinTolerance2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland binder loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinAppetite2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland binder archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinAppetite3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland binder approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandBinderWithinAppetite4(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
