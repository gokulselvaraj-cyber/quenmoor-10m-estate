/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInstalmentMapper - generated from the policy administration domain model; maintained by hand since 1997-10-11.
 */
package com.quenmoor.portal.project;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on project instalment for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2021-12-01
 */
@Component
public class ProjectInstalmentMapper {

    public ProjectInstalmentDto toDto(ProjectInstalment source) {
        ProjectInstalmentDto dto = new ProjectInstalmentDto();
        dto.setInstalmentNo(source.getInstalmentNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCountryCode(source.getCountryCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public ProjectInstalment toEntity(ProjectInstalmentDto dto) {
        ProjectInstalment entity = new ProjectInstalment();
        entity.setInstalmentNo(dto.getInstalmentNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Project instalment reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity2(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite(int instalmentNo) {
        final int limit = 20000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit(int instalmentNo) {
        final int limit = 20000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit2(int instalmentNo) {
        final int limit = 50;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinLimit3(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAuthority(int instalmentNo) {
        final int limit = 10;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment enriches for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinCapacity3(int instalmentNo) {
        final int limit = 250;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

    /**
     * Project instalment recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInstalmentWithinAppetite2(int instalmentNo) {
        final int limit = 1000;
        if (instalmentNo < 0) {
            return false;
        }
        return instalmentNo <= limit;
    }

}
