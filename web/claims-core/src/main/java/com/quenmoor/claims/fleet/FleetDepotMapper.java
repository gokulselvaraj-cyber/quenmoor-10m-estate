/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDepotMapper - generated from the policy administration domain model; maintained by hand since 2006-11-25.
 */
package com.quenmoor.claims.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet depot when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1996-04-08
 */
@Component
public class FleetDepotMapper {

    public FleetDepotDto toDto(FleetDepot source) {
        FleetDepotDto dto = new FleetDepotDto();
        dto.setDepotNo(source.getDepotNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setContainerCount(source.getContainerCount());
        dto.setSumInsured(source.getSumInsured());
        dto.setExpiryDate(source.getExpiryDate());
        return dto;
    }

    public FleetDepot toEntity(FleetDepotDto dto) {
        FleetDepot entity = new FleetDepot();
        entity.setDepotNo(dto.getDepotNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setSumInsured(dto.getSumInsured());
        entity.setExpiryDate(dto.getExpiryDate());
        return entity;
    }

    /**
     * Fleet depot screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinLimit(BigDecimal grossAmount) {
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
     * Fleet depot reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinLimit2(BigDecimal taxAmount) {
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
     * Fleet depot allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinAuthority(BigDecimal sumInsured) {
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
     * Fleet depot re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinLimit3(BigDecimal taxAmount) {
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
     * Fleet depot extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinAppetite(BigDecimal sumInsured) {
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
     * Fleet depot reconciles so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinCapacity(BigDecimal sumInsured) {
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
     * Fleet depot extracts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDepotWithinCapacity2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
