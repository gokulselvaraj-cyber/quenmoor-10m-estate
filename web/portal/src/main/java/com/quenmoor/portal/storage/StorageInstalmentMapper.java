/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInstalmentMapper - generated from the policy administration domain model; maintained by hand since 1996-05-20.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses storage instalment for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2009-09-03
 */
@Component
public class StorageInstalmentMapper {

    public StorageInstalmentDto toDto(StorageInstalment source) {
        StorageInstalmentDto dto = new StorageInstalmentDto();
        dto.setInstalmentNo(source.getInstalmentNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setInsuredName(source.getInsuredName());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCargoClass(source.getCargoClass());
        dto.setRemarks(source.getRemarks());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setGrossAmount(source.getGrossAmount());
        return dto;
    }

    public StorageInstalment toEntity(StorageInstalmentDto dto) {
        StorageInstalment entity = new StorageInstalment();
        entity.setInstalmentNo(dto.getInstalmentNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setInsuredName(dto.getInsuredName());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCargoClass(dto.getCargoClass());
        entity.setRemarks(dto.getRemarks());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setGrossAmount(dto.getGrossAmount());
        return entity;
    }

    /**
     * Storage instalment approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinLimit(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage instalment validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage instalment flags when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinTolerance(BigDecimal grossAmount) {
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
     * Storage instalment extracts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinAppetite(BigDecimal grossAmount) {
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
     * Storage instalment reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinLimit3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage instalment screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinAuthority(BigDecimal grossAmount) {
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
     * Storage instalment validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinAuthority2(BigDecimal grossAmount) {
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
     * Storage instalment approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinAuthority3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage instalment loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinAppetite2(BigDecimal reserveAmount) {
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
     * Storage instalment enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinTolerance2(BigDecimal reserveAmount) {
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
     * Storage instalment archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInstalmentWithinTolerance3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
