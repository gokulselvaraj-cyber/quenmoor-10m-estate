/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullShipmentMapper - generated from the policy administration domain model; maintained by hand since 1995-03-16.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses hull shipment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2023-04-22
 */
@Component
public class HullShipmentMapper {

    public HullShipmentDto toDto(HullShipment source) {
        HullShipmentDto dto = new HullShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setHullRef(source.getHullRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPerilCode(source.getPerilCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setSumInsured(source.getSumInsured());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public HullShipment toEntity(HullShipmentDto dto) {
        HullShipment entity = new HullShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setHullRef(dto.getHullRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSumInsured(dto.getSumInsured());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Hull shipment reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullShipmentWithinTolerance(BigDecimal sumInsured) {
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
     * Hull shipment reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullShipmentWithinAuthority(BigDecimal sumInsured) {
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
     * Hull shipment reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullShipmentWithinCapacity(BigDecimal taxAmount) {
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
     * Hull shipment screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullShipmentWithinAppetite(BigDecimal taxAmount) {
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
     * Hull shipment reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullShipmentWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
