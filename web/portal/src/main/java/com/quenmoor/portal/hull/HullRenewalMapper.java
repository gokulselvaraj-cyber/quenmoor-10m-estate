/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullRenewalMapper - generated from the policy administration domain model; maintained by hand since 2006-02-01.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull renewal for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1994-12-10
 */
@Component
public class HullRenewalMapper {

    public HullRenewalDto toDto(HullRenewal source) {
        HullRenewalDto dto = new HullRenewalDto();
        dto.setRenewalNo(source.getRenewalNo());
        dto.setHullRef(source.getHullRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setPriority(source.getPriority());
        dto.setInsuredName(source.getInsuredName());
        dto.setSumInsured(source.getSumInsured());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public HullRenewal toEntity(HullRenewalDto dto) {
        HullRenewal entity = new HullRenewal();
        entity.setRenewalNo(dto.getRenewalNo());
        entity.setHullRef(dto.getHullRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setPriority(dto.getPriority());
        entity.setInsuredName(dto.getInsuredName());
        entity.setSumInsured(dto.getSumInsured());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Hull renewal allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinCapacity(BigDecimal netAmount) {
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
     * Hull renewal archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinTolerance(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull renewal validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinCapacity2(BigDecimal sumInsured) {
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
     * Hull renewal extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinAppetite(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull renewal validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinAuthority(BigDecimal grossAmount) {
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
     * Hull renewal re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinAppetite2(BigDecimal grossAmount) {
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
     * Hull renewal reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinCapacity3(BigDecimal sumInsured) {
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
     * Hull renewal allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinCapacity4(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull renewal extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinLimit(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Hull renewal allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullRenewalWithinAppetite3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
