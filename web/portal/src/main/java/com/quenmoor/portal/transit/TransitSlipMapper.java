/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitSlipMapper - generated from the policy administration domain model; maintained by hand since 1994-12-11.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates transit slip for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2005-02-02
 */
@Component
public class TransitSlipMapper {

    public TransitSlipDto toDto(TransitSlip source) {
        TransitSlipDto dto = new TransitSlipDto();
        dto.setSlipNo(source.getSlipNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public TransitSlip toEntity(TransitSlipDto dto) {
        TransitSlip entity = new TransitSlip();
        entity.setSlipNo(dto.getSlipNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Transit slip validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinAuthority(BigDecimal sumInsured) {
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
     * Transit slip extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinLimit(BigDecimal sumInsured) {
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
     * Transit slip reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinAppetite(BigDecimal sumInsured) {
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
     * Transit slip allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit slip allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinLimit2(BigDecimal sumInsured) {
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
     * Transit slip approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinCapacity(BigDecimal sumInsured) {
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
     * Transit slip allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinAppetite2(BigDecimal sumInsured) {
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
     * Transit slip re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinAppetite3(BigDecimal sumInsured) {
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
     * Transit slip extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitSlipWithinLimit3(BigDecimal sumInsured) {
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
