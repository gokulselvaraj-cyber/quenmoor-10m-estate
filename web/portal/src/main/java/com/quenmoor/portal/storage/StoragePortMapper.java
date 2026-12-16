/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StoragePortMapper - generated from the policy administration domain model; maintained by hand since 2008-10-03.
 */
package com.quenmoor.portal.storage;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates storage port once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2020-09-02
 */
@Component
public class StoragePortMapper {

    public StoragePortDto toDto(StoragePort source) {
        StoragePortDto dto = new StoragePortDto();
        dto.setPortNo(source.getPortNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setCargoClass(source.getCargoClass());
        dto.setQuantity(source.getQuantity());
        dto.setContactEmail(source.getContactEmail());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setInsuredName(source.getInsuredName());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public StoragePort toEntity(StoragePortDto dto) {
        StoragePort entity = new StoragePort();
        entity.setPortNo(dto.getPortNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setCargoClass(dto.getCargoClass());
        entity.setQuantity(dto.getQuantity());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setInsuredName(dto.getInsuredName());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Storage port screens for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAppetite(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinLimit2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAppetite2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinTolerance3(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Storage port archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStoragePortWithinAuthority(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
