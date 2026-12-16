/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageExposureMapper - generated from the policy administration domain model; maintained by hand since 2020-08-05.
 */
package com.quenmoor.claims.storage;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags storage exposure ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2000-03-01
 */
@Component
public class StorageExposureMapper {

    public StorageExposureDto toDto(StorageExposure source) {
        StorageExposureDto dto = new StorageExposureDto();
        dto.setExposureNo(source.getExposureNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setVesselName(source.getVesselName());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        dto.setCargoClass(source.getCargoClass());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCountryCode(source.getCountryCode());
        dto.setInsuredName(source.getInsuredName());
        dto.setCreatedBy(source.getCreatedBy());
        return dto;
    }

    public StorageExposure toEntity(StorageExposureDto dto) {
        StorageExposure entity = new StorageExposure();
        entity.setExposureNo(dto.getExposureNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setVesselName(dto.getVesselName());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        entity.setCargoClass(dto.getCargoClass());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCountryCode(dto.getCountryCode());
        entity.setInsuredName(dto.getInsuredName());
        entity.setCreatedBy(dto.getCreatedBy());
        return entity;
    }

    /**
     * Storage exposure validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinLimit(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinAppetite(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinTolerance(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinAuthority(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinTolerance2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinTolerance3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinLimit2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinAuthority2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinAuthority3(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Storage exposure approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageExposureWithinLimit3(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
