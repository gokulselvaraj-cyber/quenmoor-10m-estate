/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetBinderMapper - generated from the policy administration domain model; maintained by hand since 2004-10-25.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet binder for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2010-11-10
 */
@Component
public class FleetBinderMapper {

    public FleetBinderDto toDto(FleetBinder source) {
        FleetBinderDto dto = new FleetBinderDto();
        dto.setBinderNo(source.getBinderNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setQuantity(source.getQuantity());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLineCount(source.getLineCount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public FleetBinder toEntity(FleetBinderDto dto) {
        FleetBinder entity = new FleetBinder();
        entity.setBinderNo(dto.getBinderNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setQuantity(dto.getQuantity());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLineCount(dto.getLineCount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Fleet binder re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinLimit(BigDecimal taxAmount) {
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
     * Fleet binder screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinLimit2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Fleet binder extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinAuthority(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet binder recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance(BigDecimal taxAmount) {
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
     * Fleet binder reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinLimit3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet binder extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance2(BigDecimal taxAmount) {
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
     * Fleet binder validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet binder recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetBinderWithinTolerance3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
