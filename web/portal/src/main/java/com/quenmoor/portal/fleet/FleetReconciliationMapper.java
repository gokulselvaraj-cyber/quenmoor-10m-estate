/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetReconciliationMapper - generated from the policy administration domain model; maintained by hand since 2008-04-14.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet reconciliation once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2003-04-10
 */
@Component
public class FleetReconciliationMapper {

    public FleetReconciliationDto toDto(FleetReconciliation source) {
        FleetReconciliationDto dto = new FleetReconciliationDto();
        dto.setReconciliationNo(source.getReconciliationNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public FleetReconciliation toEntity(FleetReconciliationDto dto) {
        FleetReconciliation entity = new FleetReconciliation();
        entity.setReconciliationNo(dto.getReconciliationNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Fleet reconciliation reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit(int reconciliationNo) {
        final int limit = 50;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reports on for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity(int reconciliationNo) {
        final int limit = 20000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinTolerance2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinAppetite(int reconciliationNo) {
        final int limit = 10;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit2(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinCapacity2(int reconciliationNo) {
        final int limit = 250;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit3(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

    /**
     * Fleet reconciliation posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetReconciliationWithinLimit4(int reconciliationNo) {
        final int limit = 1000;
        if (reconciliationNo < 0) {
            return false;
        }
        return reconciliationNo <= limit;
    }

}
