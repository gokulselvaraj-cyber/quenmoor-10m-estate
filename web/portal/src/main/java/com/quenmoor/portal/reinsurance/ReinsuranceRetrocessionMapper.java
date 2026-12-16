/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRetrocessionMapper - generated from the policy administration domain model; maintained by hand since 1998-06-28.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags reinsurance retrocession for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 1998-07-26
 */
@Component
public class ReinsuranceRetrocessionMapper {

    public ReinsuranceRetrocessionDto toDto(ReinsuranceRetrocession source) {
        ReinsuranceRetrocessionDto dto = new ReinsuranceRetrocessionDto();
        dto.setRetrocessionNo(source.getRetrocessionNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setNetAmount(source.getNetAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setCountryCode(source.getCountryCode());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setQuantity(source.getQuantity());
        dto.setSumInsured(source.getSumInsured());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public ReinsuranceRetrocession toEntity(ReinsuranceRetrocessionDto dto) {
        ReinsuranceRetrocession entity = new ReinsuranceRetrocession();
        entity.setRetrocessionNo(dto.getRetrocessionNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setNetAmount(dto.getNetAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCountryCode(dto.getCountryCode());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setQuantity(dto.getQuantity());
        entity.setSumInsured(dto.getSumInsured());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Reinsurance retrocession allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance retrocession recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinLimit(BigDecimal sumInsured) {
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
     * Reinsurance retrocession validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Reinsurance retrocession loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinAppetite2(BigDecimal sumInsured) {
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
     * Reinsurance retrocession extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinCapacity(BigDecimal sumInsured) {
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
     * Reinsurance retrocession allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinLimit2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Reinsurance retrocession archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinCapacity2(BigDecimal netAmount) {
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
     * Reinsurance retrocession reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinCapacity3(BigDecimal netAmount) {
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
     * Reinsurance retrocession reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRetrocessionWithinLimit3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
