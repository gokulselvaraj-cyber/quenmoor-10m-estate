/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandInstalmentMapper - generated from the policy administration domain model; maintained by hand since 2006-07-26.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates inland instalment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2004-06-20
 */
@Component
public class InlandInstalmentMapper {

    public InlandInstalmentDto toDto(InlandInstalment source) {
        InlandInstalmentDto dto = new InlandInstalmentDto();
        dto.setInstalmentNo(source.getInstalmentNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setSumInsured(source.getSumInsured());
        dto.setInsuredName(source.getInsuredName());
        dto.setRatePct(source.getRatePct());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setStatusCode(source.getStatusCode());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public InlandInstalment toEntity(InlandInstalmentDto dto) {
        InlandInstalment entity = new InlandInstalment();
        entity.setInstalmentNo(dto.getInstalmentNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSumInsured(dto.getSumInsured());
        entity.setInsuredName(dto.getInsuredName());
        entity.setRatePct(dto.getRatePct());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setStatusCode(dto.getStatusCode());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Inland instalment approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinAppetite(BigDecimal sumInsured) {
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
     * Inland instalment archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinAppetite2(BigDecimal deductibleAmount) {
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
     * Inland instalment screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland instalment reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinAppetite3(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland instalment validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinLimit(BigDecimal ratePct) {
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
     * Inland instalment posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinTolerance(BigDecimal deductibleAmount) {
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
     * Inland instalment screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland instalment enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinAppetite4(BigDecimal taxAmount) {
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
     * Inland instalment flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinCapacity2(BigDecimal ratePct) {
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
     * Inland instalment extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandInstalmentWithinLimit2(BigDecimal taxAmount) {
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
