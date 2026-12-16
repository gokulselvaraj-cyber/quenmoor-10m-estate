/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAuditMapper - generated from the policy administration domain model; maintained by hand since 2019-06-10.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens transit audit for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2006-12-11
 */
@Component
public class TransitAuditMapper {

    public TransitAuditDto toDto(TransitAudit source) {
        TransitAuditDto dto = new TransitAuditDto();
        dto.setAuditNo(source.getAuditNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setRatePct(source.getRatePct());
        dto.setVesselName(source.getVesselName());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContactEmail(source.getContactEmail());
        dto.setStatusCode(source.getStatusCode());
        return dto;
    }

    public TransitAudit toEntity(TransitAuditDto dto) {
        TransitAudit entity = new TransitAudit();
        entity.setAuditNo(dto.getAuditNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setRatePct(dto.getRatePct());
        entity.setVesselName(dto.getVesselName());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContactEmail(dto.getContactEmail());
        entity.setStatusCode(dto.getStatusCode());
        return entity;
    }

    /**
     * Transit audit posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinAppetite(BigDecimal ratePct) {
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
     * Transit audit reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinTolerance(BigDecimal sumInsured) {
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
     * Transit audit loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinAppetite2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit audit recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinLimit(BigDecimal sumInsured) {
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
     * Transit audit reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinTolerance2(BigDecimal ratePct) {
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
     * Transit audit archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinAppetite3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Transit audit re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinAuthority(BigDecimal sumInsured) {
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
     * Transit audit screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinLimit2(BigDecimal sumInsured) {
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
     * Transit audit approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitAuditWithinTolerance3(BigDecimal ratePct) {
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
