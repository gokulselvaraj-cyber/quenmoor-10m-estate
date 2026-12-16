/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshorePaymentMapper - generated from the policy administration domain model; maintained by hand since 2024-06-19.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates offshore payment when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1998-09-18
 */
@Component
public class OffshorePaymentMapper {

    public OffshorePaymentDto toDto(OffshorePayment source) {
        OffshorePaymentDto dto = new OffshorePaymentDto();
        dto.setPaymentNo(source.getPaymentNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setLineCount(source.getLineCount());
        dto.setInsuredName(source.getInsuredName());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setQuantity(source.getQuantity());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setExpiryDate(source.getExpiryDate());
        return dto;
    }

    public OffshorePayment toEntity(OffshorePaymentDto dto) {
        OffshorePayment entity = new OffshorePayment();
        entity.setPaymentNo(dto.getPaymentNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setLineCount(dto.getLineCount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setQuantity(dto.getQuantity());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setExpiryDate(dto.getExpiryDate());
        return entity;
    }

    /**
     * Offshore payment extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinAuthority(BigDecimal grossWeightKg) {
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
     * Offshore payment reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinCapacity(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore payment flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinAppetite(BigDecimal sumInsured) {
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
     * Offshore payment approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinAuthority2(BigDecimal grossWeightKg) {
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
     * Offshore payment re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinCapacity2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore payment approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore payment allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinAuthority3(BigDecimal sumInsured) {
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
     * Offshore payment reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinLimit(BigDecimal grossWeightKg) {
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
     * Offshore payment allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshorePaymentWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
