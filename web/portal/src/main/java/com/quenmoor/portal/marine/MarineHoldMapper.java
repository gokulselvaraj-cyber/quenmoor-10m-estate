/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineHoldMapper - generated from the policy administration domain model; maintained by hand since 2021-10-21.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts marine hold when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2000-05-15
 */
@Component
public class MarineHoldMapper {

    public MarineHoldDto toDto(MarineHold source) {
        MarineHoldDto dto = new MarineHoldDto();
        dto.setHoldNo(source.getHoldNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setRatePct(source.getRatePct());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setNetAmount(source.getNetAmount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public MarineHold toEntity(MarineHoldDto dto) {
        MarineHold entity = new MarineHold();
        entity.setHoldNo(dto.getHoldNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setRatePct(dto.getRatePct());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Marine hold screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinLimit(BigDecimal sumInsured) {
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
     * Marine hold reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinAuthority(BigDecimal sumInsured) {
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
     * Marine hold validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinCapacity(BigDecimal netAmount) {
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
     * Marine hold loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinAuthority2(BigDecimal sumInsured) {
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
     * Marine hold re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinLimit2(BigDecimal sumInsured) {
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
     * Marine hold enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinLimit3(BigDecimal sumInsured) {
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
     * Marine hold re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinCapacity2(BigDecimal ratePct) {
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
     * Marine hold loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinLimit4(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Marine hold allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinCapacity3(BigDecimal netAmount) {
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
     * Marine hold enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinAuthority3(BigDecimal ratePct) {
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
     * Marine hold re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineHoldWithinCapacity4(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
