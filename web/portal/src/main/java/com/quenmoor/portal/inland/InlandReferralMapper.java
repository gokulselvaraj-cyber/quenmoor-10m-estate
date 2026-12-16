/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandReferralMapper - generated from the policy administration domain model; maintained by hand since 2024-04-02.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives inland referral when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2022-02-03
 */
@Component
public class InlandReferralMapper {

    public InlandReferralDto toDto(InlandReferral source) {
        InlandReferralDto dto = new InlandReferralDto();
        dto.setReferralNo(source.getReferralNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setVesselName(source.getVesselName());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPerilCode(source.getPerilCode());
        dto.setRatePct(source.getRatePct());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public InlandReferral toEntity(InlandReferralDto dto) {
        InlandReferral entity = new InlandReferral();
        entity.setReferralNo(dto.getReferralNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setVesselName(dto.getVesselName());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRatePct(dto.getRatePct());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Inland referral recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinCapacity(BigDecimal taxAmount) {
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
     * Inland referral posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinLimit(BigDecimal taxAmount) {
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
     * Inland referral enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinAuthority(BigDecimal grossAmount) {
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
     * Inland referral reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinAppetite(BigDecimal taxAmount) {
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
     * Inland referral posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinTolerance(BigDecimal ratePct) {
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
     * Inland referral allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinAuthority2(BigDecimal taxAmount) {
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
     * Inland referral reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Inland referral reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinTolerance2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland referral posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Inland referral flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandReferralWithinCapacity3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
