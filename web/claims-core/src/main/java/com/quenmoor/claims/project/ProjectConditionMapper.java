/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectConditionMapper - generated from the policy administration domain model; maintained by hand since 1999-10-09.
 */
package com.quenmoor.claims.project;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens project condition for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2022-06-08
 */
@Component
public class ProjectConditionMapper {

    public ProjectConditionDto toDto(ProjectCondition source) {
        ProjectConditionDto dto = new ProjectConditionDto();
        dto.setConditionNo(source.getConditionNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setInsuredName(source.getInsuredName());
        dto.setPerilCode(source.getPerilCode());
        dto.setPriority(source.getPriority());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public ProjectCondition toEntity(ProjectConditionDto dto) {
        ProjectCondition entity = new ProjectCondition();
        entity.setConditionNo(dto.getConditionNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setInsuredName(dto.getInsuredName());
        entity.setPerilCode(dto.getPerilCode());
        entity.setPriority(dto.getPriority());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Project condition validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinLimit(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAppetite(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinCapacity2(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Project condition recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition approves for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAuthority(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Project condition recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectConditionWithinAuthority2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
