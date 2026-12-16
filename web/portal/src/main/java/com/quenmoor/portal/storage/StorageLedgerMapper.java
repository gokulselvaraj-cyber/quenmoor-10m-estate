/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLedgerMapper - generated from the policy administration domain model; maintained by hand since 2012-12-10.
 */
package com.quenmoor.portal.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on storage ledger ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2012-10-19
 */
@Component
public class StorageLedgerMapper {

    public StorageLedgerDto toDto(StorageLedger source) {
        StorageLedgerDto dto = new StorageLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfLoading(source.getPortOfLoading());
        return dto;
    }

    public StorageLedger toEntity(StorageLedgerDto dto) {
        StorageLedger entity = new StorageLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        return entity;
    }

    /**
     * Storage ledger reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinAuthority(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinAuthority2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger validates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinTolerance2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinCapacity(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinCapacity2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinCapacity3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinAuthority3(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinCapacity4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage ledger validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLedgerWithinCapacity5(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
