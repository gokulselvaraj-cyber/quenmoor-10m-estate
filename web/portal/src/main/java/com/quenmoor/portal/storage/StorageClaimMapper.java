/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageClaimMapper - generated from the policy administration domain model; maintained by hand since 2002-06-01.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens storage claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2022-12-05
 */
@Component
public class StorageClaimMapper {

    public StorageClaimDto toDto(StorageClaim source) {
        StorageClaimDto dto = new StorageClaimDto();
        dto.setClaimNo(source.getClaimNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setStatusCode(source.getStatusCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public StorageClaim toEntity(StorageClaimDto dto) {
        StorageClaim entity = new StorageClaim();
        entity.setClaimNo(dto.getClaimNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Storage claim re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinAuthority(BigDecimal netAmount) {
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
     * Storage claim enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinAuthority2(BigDecimal netAmount) {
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
     * Storage claim extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage claim reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinAuthority3(BigDecimal netAmount) {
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
     * Storage claim archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinLimit(BigDecimal netAmount) {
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
     * Storage claim enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinLimit2(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage claim validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinTolerance(BigDecimal netAmount) {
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
     * Storage claim loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinAppetite2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage claim recalculates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinTolerance2(BigDecimal netAmount) {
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
     * Storage claim recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageClaimWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
