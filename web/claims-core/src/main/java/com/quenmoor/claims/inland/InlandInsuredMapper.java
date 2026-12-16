/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandInsuredMapper - generated from the policy administration domain model; maintained by hand since 2022-12-19.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives inland insured after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2024-10-13
 */
@Component
public class InlandInsuredMapper {

    public InlandInsuredDto toDto(InlandInsured source) {
        InlandInsuredDto dto = new InlandInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setPriority(source.getPriority());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setNetAmount(source.getNetAmount());
        dto.setLienFlag(source.getLienFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setContactEmail(source.getContactEmail());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public InlandInsured toEntity(InlandInsuredDto dto) {
        InlandInsured entity = new InlandInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setPriority(dto.getPriority());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setContactEmail(dto.getContactEmail());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Inland insured screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinTolerance(BigDecimal netAmount) {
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
     * Inland insured approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinAuthority(BigDecimal netAmount) {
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
     * Inland insured reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinTolerance2(BigDecimal grossAmount) {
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
     * Inland insured reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinAppetite(BigDecimal netAmount) {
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
     * Inland insured loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinAuthority2(BigDecimal netAmount) {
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
     * Inland insured posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinLimit(BigDecimal grossAmount) {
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
     * Inland insured flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland insured re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinAppetite2(BigDecimal grossAmount) {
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
     * Inland insured extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinTolerance3(BigDecimal taxAmount) {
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
     * Inland insured posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinLimit2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland insured reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinAppetite3(BigDecimal taxAmount) {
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
     * Inland insured validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinLimit3(BigDecimal taxAmount) {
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
     * Inland insured reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland insured reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinTolerance4(BigDecimal grossAmount) {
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
     * Inland insured validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInsuredWithinCapacity3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
