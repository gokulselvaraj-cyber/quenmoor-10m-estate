/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitIncidentMapper - generated from the policy administration domain model; maintained by hand since 2002-09-11.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses transit incident so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2007-05-15
 */
@Component
public class TransitIncidentMapper {

    public TransitIncidentDto toDto(TransitIncident source) {
        TransitIncidentDto dto = new TransitIncidentDto();
        dto.setIncidentNo(source.getIncidentNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setVesselName(source.getVesselName());
        dto.setStatusCode(source.getStatusCode());
        dto.setContactEmail(source.getContactEmail());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setLienFlag(source.getLienFlag());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setPriority(source.getPriority());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setSumInsured(source.getSumInsured());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public TransitIncident toEntity(TransitIncidentDto dto) {
        TransitIncident entity = new TransitIncident();
        entity.setIncidentNo(dto.getIncidentNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setVesselName(dto.getVesselName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setContactEmail(dto.getContactEmail());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setLienFlag(dto.getLienFlag());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setPriority(dto.getPriority());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Transit incident reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAppetite(BigDecimal ratePct) {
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
     * Transit incident reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinCapacity(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit incident recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit incident reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAppetite2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit incident flags for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinCapacity2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit incident reverses for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAppetite3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit incident reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinCapacity3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit incident loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinCapacity4(BigDecimal ratePct) {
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
     * Transit incident reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinCapacity5(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Transit incident archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Transit incident recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit incident flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAuthority3(BigDecimal ratePct) {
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
     * Transit incident allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAuthority4(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Transit incident enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitIncidentWithinAppetite4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
