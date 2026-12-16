/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetSlipMapper - generated from the policy administration domain model; maintained by hand since 2020-11-07.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet slip ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1998-03-28
 */
@Component
public class FleetSlipMapper {

    public FleetSlipDto toDto(FleetSlip source) {
        FleetSlipDto dto = new FleetSlipDto();
        dto.setSlipNo(source.getSlipNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setRatePct(source.getRatePct());
        dto.setLineCount(source.getLineCount());
        dto.setContainerCount(source.getContainerCount());
        dto.setContactEmail(source.getContactEmail());
        dto.setCargoClass(source.getCargoClass());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public FleetSlip toEntity(FleetSlipDto dto) {
        FleetSlip entity = new FleetSlip();
        entity.setSlipNo(dto.getSlipNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setRatePct(dto.getRatePct());
        entity.setLineCount(dto.getLineCount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setCargoClass(dto.getCargoClass());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Fleet slip allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet slip recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet slip loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinCapacity(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet slip re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet slip archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinLimit2(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Fleet slip screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinCapacity2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Fleet slip archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetSlipWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
