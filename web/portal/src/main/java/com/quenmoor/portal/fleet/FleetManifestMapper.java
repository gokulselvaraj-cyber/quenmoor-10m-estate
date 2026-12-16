/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetManifestMapper - generated from the policy administration domain model; maintained by hand since 2021-06-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates fleet manifest once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1996-02-22
 */
@Component
public class FleetManifestMapper {

    public FleetManifestDto toDto(FleetManifest source) {
        FleetManifestDto dto = new FleetManifestDto();
        dto.setManifestNo(source.getManifestNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRemarks(source.getRemarks());
        dto.setContactEmail(source.getContactEmail());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setNetAmount(source.getNetAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public FleetManifest toEntity(FleetManifestDto dto) {
        FleetManifest entity = new FleetManifest();
        entity.setManifestNo(dto.getManifestNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRemarks(dto.getRemarks());
        entity.setContactEmail(dto.getContactEmail());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Fleet manifest reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinCapacity(BigDecimal grossAmount) {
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
     * Fleet manifest archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinCapacity2(BigDecimal netAmount) {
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
     * Fleet manifest approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinLimit(BigDecimal netAmount) {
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
     * Fleet manifest reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinAppetite(BigDecimal netAmount) {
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
     * Fleet manifest enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinAppetite2(BigDecimal grossAmount) {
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
     * Fleet manifest extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinCapacity3(BigDecimal grossAmount) {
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
     * Fleet manifest posts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetManifestWithinAppetite3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
