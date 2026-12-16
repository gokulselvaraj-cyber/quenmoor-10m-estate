/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSettlementMapper - generated from the policy administration domain model; maintained by hand since 2004-06-26.
 */
package com.quenmoor.claims.inland;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates inland settlement for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2003-03-17
 */
@Component
public class InlandSettlementMapper {

    public InlandSettlementDto toDto(InlandSettlement source) {
        InlandSettlementDto dto = new InlandSettlementDto();
        dto.setSettlementNo(source.getSettlementNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setLienFlag(source.getLienFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setContainerCount(source.getContainerCount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPriority(source.getPriority());
        dto.setBrokerRef(source.getBrokerRef());
        return dto;
    }

    public InlandSettlement toEntity(InlandSettlementDto dto) {
        InlandSettlement entity = new InlandSettlement();
        entity.setSettlementNo(dto.getSettlementNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setLienFlag(dto.getLienFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setContainerCount(dto.getContainerCount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPriority(dto.getPriority());
        entity.setBrokerRef(dto.getBrokerRef());
        return entity;
    }

    /**
     * Inland settlement reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement reverses when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinTolerance(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland settlement reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland settlement extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity3(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland settlement extracts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity4(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity5(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinTolerance3(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity6(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinCapacity7(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinTolerance4(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland settlement archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinAppetite(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Inland settlement loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Inland settlement allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandSettlementWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
