/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageStatementMapper - generated from the policy administration domain model; maintained by hand since 2022-07-20.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads storage statement so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2022-05-04
 */
@Component
public class StorageStatementMapper {

    public StorageStatementDto toDto(StorageStatement source) {
        StorageStatementDto dto = new StorageStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setSumInsured(source.getSumInsured());
        dto.setVesselName(source.getVesselName());
        dto.setInsuredName(source.getInsuredName());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setPriority(source.getPriority());
        dto.setCreatedBy(source.getCreatedBy());
        return dto;
    }

    public StorageStatement toEntity(StorageStatementDto dto) {
        StorageStatement entity = new StorageStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setSumInsured(dto.getSumInsured());
        entity.setVesselName(dto.getVesselName());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setPriority(dto.getPriority());
        entity.setCreatedBy(dto.getCreatedBy());
        return entity;
    }

    /**
     * Storage statement allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit(BigDecimal sumInsured) {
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
     * Storage statement enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAppetite(BigDecimal sumInsured) {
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
     * Storage statement flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority2(BigDecimal sumInsured) {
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
     * Storage statement enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority3(BigDecimal sumInsured) {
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
     * Storage statement recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority4(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit2(BigDecimal sumInsured) {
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
     * Storage statement re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority5(BigDecimal sumInsured) {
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
     * Storage statement reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit3(BigDecimal sumInsured) {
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
     * Storage statement loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority6(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Storage statement archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAuthority7(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAppetite3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAppetite4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit4(BigDecimal sumInsured) {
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
     * Storage statement re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit5(BigDecimal sumInsured) {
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
     * Storage statement reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinLimit6(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage statement allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageStatementWithinAppetite5(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
