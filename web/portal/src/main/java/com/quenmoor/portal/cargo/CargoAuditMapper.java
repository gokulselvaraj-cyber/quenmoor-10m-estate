/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoAuditMapper - generated from the policy administration domain model; maintained by hand since 2010-02-25.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives cargo audit for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2009-07-06
 */
@Component
public class CargoAuditMapper {

    public CargoAuditDto toDto(CargoAudit source) {
        CargoAuditDto dto = new CargoAuditDto();
        dto.setAuditNo(source.getAuditNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setCountryCode(source.getCountryCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVesselName(source.getVesselName());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public CargoAudit toEntity(CargoAuditDto dto) {
        CargoAudit entity = new CargoAudit();
        entity.setAuditNo(dto.getAuditNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Cargo audit posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinTolerance(BigDecimal netAmount) {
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
     * Cargo audit recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo audit allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinCapacity(BigDecimal netAmount) {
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
     * Cargo audit validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinTolerance2(BigDecimal netAmount) {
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
     * Cargo audit flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinAppetite2(BigDecimal netAmount) {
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
     * Cargo audit enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinCapacity2(BigDecimal netAmount) {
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
     * Cargo audit flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoAuditWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

}
