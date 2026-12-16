/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInsuredMapper - generated from the policy administration domain model; maintained by hand since 2023-01-23.
 */
package com.quenmoor.claims.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts storage insured for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1995-09-07
 */
@Component
public class StorageInsuredMapper {

    public StorageInsuredDto toDto(StorageInsured source) {
        StorageInsuredDto dto = new StorageInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setRemarks(source.getRemarks());
        dto.setContainerCount(source.getContainerCount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setQuantity(source.getQuantity());
        dto.setCountryCode(source.getCountryCode());
        dto.setLienFlag(source.getLienFlag());
        dto.setContactEmail(source.getContactEmail());
        return dto;
    }

    public StorageInsured toEntity(StorageInsuredDto dto) {
        StorageInsured entity = new StorageInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setRemarks(dto.getRemarks());
        entity.setContainerCount(dto.getContainerCount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setQuantity(dto.getQuantity());
        entity.setCountryCode(dto.getCountryCode());
        entity.setLienFlag(dto.getLienFlag());
        entity.setContactEmail(dto.getContactEmail());
        return entity;
    }

    /**
     * Storage insured validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured archives once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAuthority2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite4(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinTolerance(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured approves for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAuthority3(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite5(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinLimit2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite6(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinLimit3(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinTolerance2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinLimit4(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured extracts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinCapacity2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinLimit5(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Storage insured screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAppetite7(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage insured enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageInsuredWithinAuthority4(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
