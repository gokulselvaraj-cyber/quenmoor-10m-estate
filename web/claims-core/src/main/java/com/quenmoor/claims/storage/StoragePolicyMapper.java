/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePolicyMapper - generated from the policy administration domain model; maintained by hand since 2016-02-12.
 */
package com.quenmoor.claims.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates storage policy after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1994-12-14
 */
@Component
public class StoragePolicyMapper {

    public StoragePolicyDto toDto(StoragePolicy source) {
        StoragePolicyDto dto = new StoragePolicyDto();
        dto.setPolicyNo(source.getPolicyNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setVesselName(source.getVesselName());
        dto.setStatusCode(source.getStatusCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setLienFlag(source.getLienFlag());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public StoragePolicy toEntity(StoragePolicyDto dto) {
        StoragePolicy entity = new StoragePolicy();
        entity.setPolicyNo(dto.getPolicyNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setVesselName(dto.getVesselName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setLienFlag(dto.getLienFlag());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Storage policy recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority2(int policyNo) {
        final int limit = 1000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit2(int policyNo) {
        final int limit = 10;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAppetite(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority3(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit3(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority4(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinTolerance(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit4(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority5(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit5(int policyNo) {
        final int limit = 250;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAuthority6(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity2(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinLimit6(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity3(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity4(int policyNo) {
        final int limit = 50;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinCapacity5(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

    /**
     * Storage policy archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePolicyWithinAppetite2(int policyNo) {
        final int limit = 20000;
        if (policyNo < 0) {
            return false;
        }
        return policyNo <= limit;
    }

}
