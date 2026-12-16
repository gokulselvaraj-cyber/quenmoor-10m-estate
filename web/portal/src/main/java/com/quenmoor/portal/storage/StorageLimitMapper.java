/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageLimitMapper - generated from the policy administration domain model; maintained by hand since 2011-09-03.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves storage limit for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2011-12-09
 */
@Component
public class StorageLimitMapper {

    public StorageLimitDto toDto(StorageLimit source) {
        StorageLimitDto dto = new StorageLimitDto();
        dto.setLimitNo(source.getLimitNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setRatePct(source.getRatePct());
        dto.setContactEmail(source.getContactEmail());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setPerilCode(source.getPerilCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setVesselName(source.getVesselName());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setVoyageRef(source.getVoyageRef());
        return dto;
    }

    public StorageLimit toEntity(StorageLimitDto dto) {
        StorageLimit entity = new StorageLimit();
        entity.setLimitNo(dto.getLimitNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRatePct(dto.getRatePct());
        entity.setContactEmail(dto.getContactEmail());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setVesselName(dto.getVesselName());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setVoyageRef(dto.getVoyageRef());
        return entity;
    }

    /**
     * Storage limit reverses for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLimitWithinLimit(BigDecimal sumInsured) {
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
     * Storage limit screens ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLimitWithinAppetite(BigDecimal ratePct) {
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
     * Storage limit extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLimitWithinCapacity(BigDecimal sumInsured) {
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
     * Storage limit archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageLimitWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
