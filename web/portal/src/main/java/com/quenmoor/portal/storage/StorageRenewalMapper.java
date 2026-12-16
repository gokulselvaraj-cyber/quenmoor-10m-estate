/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageRenewalMapper - generated from the policy administration domain model; maintained by hand since 1998-09-05.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates storage renewal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2022-04-16
 */
@Component
public class StorageRenewalMapper {

    public StorageRenewalDto toDto(StorageRenewal source) {
        StorageRenewalDto dto = new StorageRenewalDto();
        dto.setRenewalNo(source.getRenewalNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setContainerCount(source.getContainerCount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setLineCount(source.getLineCount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setRatePct(source.getRatePct());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public StorageRenewal toEntity(StorageRenewalDto dto) {
        StorageRenewal entity = new StorageRenewal();
        entity.setRenewalNo(dto.getRenewalNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setContainerCount(dto.getContainerCount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setLineCount(dto.getLineCount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setRatePct(dto.getRatePct());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Storage renewal reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage renewal screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance2(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage renewal posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance4(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit2(BigDecimal ratePct) {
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
     * Storage renewal re-rates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinCapacity(BigDecimal ratePct) {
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
     * Storage renewal reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinTolerance5(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage renewal posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAppetite(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Storage renewal approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit3(BigDecimal ratePct) {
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
     * Storage renewal approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Storage renewal screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageRenewalWithinLimit4(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
