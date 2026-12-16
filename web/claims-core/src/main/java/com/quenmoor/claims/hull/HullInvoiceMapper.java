/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInvoiceMapper - generated from the policy administration domain model; maintained by hand since 2018-04-17.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves hull invoice when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2017-02-20
 */
@Component
public class HullInvoiceMapper {

    public HullInvoiceDto toDto(HullInvoice source) {
        HullInvoiceDto dto = new HullInvoiceDto();
        dto.setInvoiceNo(source.getInvoiceNo());
        dto.setHullRef(source.getHullRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setNetAmount(source.getNetAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public HullInvoice toEntity(HullInvoiceDto dto) {
        HullInvoice entity = new HullInvoice();
        entity.setInvoiceNo(dto.getInvoiceNo());
        entity.setHullRef(dto.getHullRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setNetAmount(dto.getNetAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Hull invoice reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinCapacity(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Hull invoice screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Hull invoice approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinAuthority2(BigDecimal netAmount) {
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
     * Hull invoice screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinCapacity2(BigDecimal netAmount) {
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
     * Hull invoice reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinLimit(BigDecimal netAmount) {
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
     * Hull invoice reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinLimit2(BigDecimal netAmount) {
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
     * Hull invoice approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinLimit3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull invoice re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinCapacity3(BigDecimal grossWeightKg) {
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
     * Hull invoice re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinTolerance(BigDecimal netAmount) {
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
     * Hull invoice posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullInvoiceWithinCapacity4(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
