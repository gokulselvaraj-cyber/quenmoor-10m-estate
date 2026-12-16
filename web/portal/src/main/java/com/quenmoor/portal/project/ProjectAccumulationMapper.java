/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAccumulationMapper - generated from the policy administration domain model; maintained by hand since 2010-01-07.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses project accumulation when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1998-09-28
 */
@Component
public class ProjectAccumulationMapper {

    public ProjectAccumulationDto toDto(ProjectAccumulation source) {
        ProjectAccumulationDto dto = new ProjectAccumulationDto();
        dto.setAccumulationNo(source.getAccumulationNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPriority(source.getPriority());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public ProjectAccumulation toEntity(ProjectAccumulationDto dto) {
        ProjectAccumulation entity = new ProjectAccumulation();
        entity.setAccumulationNo(dto.getAccumulationNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPriority(dto.getPriority());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Project accumulation posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project accumulation recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinCapacity(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinCapacity2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinCapacity3(BigDecimal ratePct) {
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
     * Project accumulation approves for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinAppetite(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinTolerance(BigDecimal ratePct) {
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
     * Project accumulation archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinLimit(BigDecimal ratePct) {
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
     * Project accumulation loads so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project accumulation validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinCapacity4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinLimit2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project accumulation allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAccumulationWithinAppetite3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
