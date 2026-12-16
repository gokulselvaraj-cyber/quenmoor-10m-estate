/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageShipmentMapper - generated from the policy administration domain model; maintained by hand since 2023-04-04.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches storage shipment after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2007-01-22
 */
@Component
public class StorageShipmentMapper {

    public StorageShipmentDto toDto(StorageShipment source) {
        StorageShipmentDto dto = new StorageShipmentDto();
        dto.setShipmentNo(source.getShipmentNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setLienFlag(source.getLienFlag());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public StorageShipment toEntity(StorageShipmentDto dto) {
        StorageShipment entity = new StorageShipment();
        entity.setShipmentNo(dto.getShipmentNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setLienFlag(dto.getLienFlag());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Storage shipment enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinTolerance(BigDecimal grossWeightKg) {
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
     * Storage shipment validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage shipment loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage shipment extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit(BigDecimal taxAmount) {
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
     * Storage shipment validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit2(BigDecimal reserveAmount) {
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
     * Storage shipment re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit3(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Storage shipment reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit4(BigDecimal taxAmount) {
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
     * Storage shipment posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit5(BigDecimal sumInsured) {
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
     * Storage shipment re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit6(BigDecimal sumInsured) {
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
     * Storage shipment posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinLimit7(BigDecimal reserveAmount) {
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
     * Storage shipment reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageShipmentWithinCapacity(BigDecimal sumInsured) {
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
