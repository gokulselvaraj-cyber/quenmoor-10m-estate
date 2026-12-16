/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitContainerMapper - generated from the policy administration domain model; maintained by hand since 1995-09-06.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves transit container so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2023-07-24
 */
@Component
public class TransitContainerMapper {

    public TransitContainerDto toDto(TransitContainer source) {
        TransitContainerDto dto = new TransitContainerDto();
        dto.setContainerNo(source.getContainerNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setContactEmail(source.getContactEmail());
        dto.setLienFlag(source.getLienFlag());
        dto.setVesselName(source.getVesselName());
        dto.setCountryCode(source.getCountryCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setStatusCode(source.getStatusCode());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSumInsured(source.getSumInsured());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setTaxAmount(source.getTaxAmount());
        return dto;
    }

    public TransitContainer toEntity(TransitContainerDto dto) {
        TransitContainer entity = new TransitContainer();
        entity.setContainerNo(dto.getContainerNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setLienFlag(dto.getLienFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setStatusCode(dto.getStatusCode());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setTaxAmount(dto.getTaxAmount());
        return entity;
    }

    /**
     * Transit container validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Transit container flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAppetite(BigDecimal taxAmount) {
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
     * Transit container screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAppetite2(BigDecimal netAmount) {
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
     * Transit container re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAppetite3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit container allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinCapacity(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit container reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinCapacity2(BigDecimal taxAmount) {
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
     * Transit container archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinCapacity3(BigDecimal deductibleAmount) {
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
     * Transit container reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAppetite4(BigDecimal netAmount) {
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
     * Transit container archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAppetite5(BigDecimal taxAmount) {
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
     * Transit container recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitContainerWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
