/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPremiumMapper - generated from the policy administration domain model; maintained by hand since 2007-02-24.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens hull premium ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2024-01-23
 */
@Component
public class HullPremiumMapper {

    public HullPremiumDto toDto(HullPremium source) {
        HullPremiumDto dto = new HullPremiumDto();
        dto.setPremiumNo(source.getPremiumNo());
        dto.setHullRef(source.getHullRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setRemarks(source.getRemarks());
        dto.setStatusCode(source.getStatusCode());
        dto.setPriority(source.getPriority());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setQuantity(source.getQuantity());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setInsuredName(source.getInsuredName());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public HullPremium toEntity(HullPremiumDto dto) {
        HullPremium entity = new HullPremium();
        entity.setPremiumNo(dto.getPremiumNo());
        entity.setHullRef(dto.getHullRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setRemarks(dto.getRemarks());
        entity.setStatusCode(dto.getStatusCode());
        entity.setPriority(dto.getPriority());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setQuantity(dto.getQuantity());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setInsuredName(dto.getInsuredName());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Hull premium archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinCapacity(BigDecimal grossAmount) {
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
     * Hull premium reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinTolerance(BigDecimal grossAmount) {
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
     * Hull premium loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull premium reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinTolerance2(BigDecimal sumInsured) {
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
     * Hull premium archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull premium validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinAppetite(BigDecimal sumInsured) {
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
     * Hull premium approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinCapacity2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull premium archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull premium screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinCapacity3(BigDecimal sumInsured) {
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
     * Hull premium reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinTolerance3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull premium flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullPremiumWithinCapacity4(BigDecimal sumInsured) {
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
