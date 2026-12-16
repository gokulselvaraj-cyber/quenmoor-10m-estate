/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetDeductibleMapper - generated from the policy administration domain model; maintained by hand since 2022-05-10.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives fleet deductible so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2005-02-13
 */
@Component
public class FleetDeductibleMapper {

    public FleetDeductibleDto toDto(FleetDeductible source) {
        FleetDeductibleDto dto = new FleetDeductibleDto();
        dto.setDeductibleNo(source.getDeductibleNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setRatePct(source.getRatePct());
        dto.setCargoClass(source.getCargoClass());
        dto.setLineCount(source.getLineCount());
        dto.setQuantity(source.getQuantity());
        dto.setVesselName(source.getVesselName());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPriority(source.getPriority());
        dto.setStatusCode(source.getStatusCode());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public FleetDeductible toEntity(FleetDeductibleDto dto) {
        FleetDeductible entity = new FleetDeductible();
        entity.setDeductibleNo(dto.getDeductibleNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRatePct(dto.getRatePct());
        entity.setCargoClass(dto.getCargoClass());
        entity.setLineCount(dto.getLineCount());
        entity.setQuantity(dto.getQuantity());
        entity.setVesselName(dto.getVesselName());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPriority(dto.getPriority());
        entity.setStatusCode(dto.getStatusCode());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Fleet deductible posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinAuthority(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet deductible approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinAuthority2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet deductible reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet deductible allocates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinAppetite(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet deductible recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinCapacity(BigDecimal sumInsured) {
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
     * Fleet deductible validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinAuthority3(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet deductible screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinLimit2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet deductible validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinAuthority4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet deductible re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinTolerance(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Fleet deductible screens for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetDeductibleWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
