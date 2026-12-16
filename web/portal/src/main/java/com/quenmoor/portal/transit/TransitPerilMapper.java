/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPerilMapper - generated from the policy administration domain model; maintained by hand since 2016-05-19.
 */
package com.quenmoor.portal.transit;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates transit peril ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2022-08-09
 */
@Component
public class TransitPerilMapper {

    public TransitPerilDto toDto(TransitPeril source) {
        TransitPerilDto dto = new TransitPerilDto();
        dto.setPerilNo(source.getPerilNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setPerilCode(source.getPerilCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPriority(source.getPriority());
        dto.setCargoClass(source.getCargoClass());
        dto.setInsuredName(source.getInsuredName());
        return dto;
    }

    public TransitPeril toEntity(TransitPerilDto dto) {
        TransitPeril entity = new TransitPeril();
        entity.setPerilNo(dto.getPerilNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setPerilCode(dto.getPerilCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPriority(dto.getPriority());
        entity.setCargoClass(dto.getCargoClass());
        entity.setInsuredName(dto.getInsuredName());
        return entity;
    }

    /**
     * Transit peril extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinCapacity(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit peril enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit peril reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinAppetite(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit peril recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinAppetite2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit peril screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinAuthority(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit peril enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitPerilWithinCapacity3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
