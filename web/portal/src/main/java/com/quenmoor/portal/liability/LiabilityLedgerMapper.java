/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityLedgerMapper - generated from the policy administration domain model; maintained by hand since 2023-06-05.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts liability ledger for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2011-12-09
 */
@Component
public class LiabilityLedgerMapper {

    public LiabilityLedgerDto toDto(LiabilityLedger source) {
        LiabilityLedgerDto dto = new LiabilityLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCountryCode(source.getCountryCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setContactEmail(source.getContactEmail());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public LiabilityLedger toEntity(LiabilityLedgerDto dto) {
        LiabilityLedger entity = new LiabilityLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setContactEmail(dto.getContactEmail());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Liability ledger posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinTolerance(BigDecimal taxAmount) {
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
     * Liability ledger reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinCapacity(BigDecimal taxAmount) {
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
     * Liability ledger screens so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinAuthority(BigDecimal taxAmount) {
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
     * Liability ledger allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Liability ledger reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinAppetite2(BigDecimal taxAmount) {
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
     * Liability ledger re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinCapacity2(BigDecimal taxAmount) {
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
     * Liability ledger enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinCapacity3(BigDecimal deductibleAmount) {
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
     * Liability ledger allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinCapacity4(BigDecimal taxAmount) {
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
     * Liability ledger approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityLedgerWithinCapacity5(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
