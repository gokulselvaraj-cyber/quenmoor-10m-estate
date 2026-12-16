/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectTreatyMapper - generated from the policy administration domain model; maintained by hand since 1997-01-20.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts project treaty after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2008-03-06
 */
@Component
public class ProjectTreatyMapper {

    public ProjectTreatyDto toDto(ProjectTreaty source) {
        ProjectTreatyDto dto = new ProjectTreatyDto();
        dto.setTreatyNo(source.getTreatyNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setRemarks(source.getRemarks());
        dto.setContainerCount(source.getContainerCount());
        dto.setVesselName(source.getVesselName());
        dto.setCountryCode(source.getCountryCode());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setQuantity(source.getQuantity());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setLienFlag(source.getLienFlag());
        return dto;
    }

    public ProjectTreaty toEntity(ProjectTreatyDto dto) {
        ProjectTreaty entity = new ProjectTreaty();
        entity.setTreatyNo(dto.getTreatyNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setRemarks(dto.getRemarks());
        entity.setContainerCount(dto.getContainerCount());
        entity.setVesselName(dto.getVesselName());
        entity.setCountryCode(dto.getCountryCode());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setQuantity(dto.getQuantity());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setLienFlag(dto.getLienFlag());
        return entity;
    }

    /**
     * Project treaty validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinAppetite(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Project treaty reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinTolerance(int quantity) {
        final int limit = 10;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project treaty loads for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinAppetite2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Project treaty recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinTolerance2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project treaty validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinTolerance3(BigDecimal grossAmount) {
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
     * Project treaty recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectTreatyWithinLimit(BigDecimal grossAmount) {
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
