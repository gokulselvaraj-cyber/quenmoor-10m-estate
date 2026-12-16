/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityAdjusterMapper - generated from the policy administration domain model; maintained by hand since 2011-06-02.
 */
package com.quenmoor.portal.liability;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags liability adjuster for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2010-12-23
 */
@Component
public class LiabilityAdjusterMapper {

    public LiabilityAdjusterDto toDto(LiabilityAdjuster source) {
        LiabilityAdjusterDto dto = new LiabilityAdjusterDto();
        dto.setAdjusterNo(source.getAdjusterNo());
        dto.setLiabilityRef(source.getLiabilityRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setLineCount(source.getLineCount());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPerilCode(source.getPerilCode());
        dto.setRemarks(source.getRemarks());
        dto.setQuantity(source.getQuantity());
        return dto;
    }

    public LiabilityAdjuster toEntity(LiabilityAdjusterDto dto) {
        LiabilityAdjuster entity = new LiabilityAdjuster();
        entity.setAdjusterNo(dto.getAdjusterNo());
        entity.setLiabilityRef(dto.getLiabilityRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPerilCode(dto.getPerilCode());
        entity.setRemarks(dto.getRemarks());
        entity.setQuantity(dto.getQuantity());
        return entity;
    }

    /**
     * Liability adjuster reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability adjuster flags before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinAppetite(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability adjuster screens once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinLimit(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability adjuster recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinTolerance(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability adjuster posts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinCapacity2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Liability adjuster allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinTolerance2(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Liability adjuster flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isLiabilityAdjusterWithinLimit2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

}
