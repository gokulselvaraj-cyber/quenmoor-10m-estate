/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRecoveryMapper - generated from the policy administration domain model; maintained by hand since 2010-03-04.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit recovery when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2022-10-01
 */
@Component
public class TransitRecoveryMapper {

    public TransitRecoveryDto toDto(TransitRecovery source) {
        TransitRecoveryDto dto = new TransitRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCountryCode(source.getCountryCode());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setLineCount(source.getLineCount());
        dto.setQuantity(source.getQuantity());
        dto.setSumInsured(source.getSumInsured());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setContactEmail(source.getContactEmail());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public TransitRecovery toEntity(TransitRecoveryDto dto) {
        TransitRecovery entity = new TransitRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCountryCode(dto.getCountryCode());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setLineCount(dto.getLineCount());
        entity.setQuantity(dto.getQuantity());
        entity.setSumInsured(dto.getSumInsured());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Transit recovery archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinCapacity(BigDecimal sumInsured) {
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
     * Transit recovery reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit recovery loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinCapacity3(BigDecimal sumInsured) {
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
     * Transit recovery reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAuthority(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit recovery reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinCapacity4(BigDecimal sumInsured) {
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
     * Transit recovery reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinCapacity5(BigDecimal sumInsured) {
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
     * Transit recovery screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit recovery archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAppetite2(BigDecimal sumInsured) {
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
     * Transit recovery screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinTolerance(BigDecimal sumInsured) {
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
     * Transit recovery reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinAuthority2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Transit recovery reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitRecoveryWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
