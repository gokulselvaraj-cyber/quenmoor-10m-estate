/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRecoveryMapper - generated from the policy administration domain model; maintained by hand since 2008-07-08.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves project recovery once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2017-05-05
 */
@Component
public class ProjectRecoveryMapper {

    public ProjectRecoveryDto toDto(ProjectRecovery source) {
        ProjectRecoveryDto dto = new ProjectRecoveryDto();
        dto.setRecoveryNo(source.getRecoveryNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPriority(source.getPriority());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setContainerCount(source.getContainerCount());
        dto.setVesselName(source.getVesselName());
        dto.setLienFlag(source.getLienFlag());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setNetAmount(source.getNetAmount());
        return dto;
    }

    public ProjectRecovery toEntity(ProjectRecoveryDto dto) {
        ProjectRecovery entity = new ProjectRecovery();
        entity.setRecoveryNo(dto.getRecoveryNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPriority(dto.getPriority());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setContainerCount(dto.getContainerCount());
        entity.setVesselName(dto.getVesselName());
        entity.setLienFlag(dto.getLienFlag());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setNetAmount(dto.getNetAmount());
        return entity;
    }

    /**
     * Project recovery enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAuthority(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery enriches for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery enriches when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Project recovery archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinCapacity4(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance4(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project recovery re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinTolerance5(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinLimit4(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project recovery allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectRecoveryWithinAuthority2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
