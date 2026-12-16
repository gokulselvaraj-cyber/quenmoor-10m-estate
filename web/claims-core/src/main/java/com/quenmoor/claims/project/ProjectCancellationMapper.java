/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectCancellationMapper - generated from the policy administration domain model; maintained by hand since 2005-09-13.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates project cancellation for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1995-09-25
 */
@Component
public class ProjectCancellationMapper {

    public ProjectCancellationDto toDto(ProjectCancellation source) {
        ProjectCancellationDto dto = new ProjectCancellationDto();
        dto.setCancellationNo(source.getCancellationNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setSumInsured(source.getSumInsured());
        dto.setRatePct(source.getRatePct());
        dto.setRemarks(source.getRemarks());
        dto.setQuantity(source.getQuantity());
        dto.setCountryCode(source.getCountryCode());
        return dto;
    }

    public ProjectCancellation toEntity(ProjectCancellationDto dto) {
        ProjectCancellation entity = new ProjectCancellation();
        entity.setCancellationNo(dto.getCancellationNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setSumInsured(dto.getSumInsured());
        entity.setRatePct(dto.getRatePct());
        entity.setRemarks(dto.getRemarks());
        entity.setQuantity(dto.getQuantity());
        entity.setCountryCode(dto.getCountryCode());
        return entity;
    }

    /**
     * Project cancellation allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinLimit(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project cancellation extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinAuthority(BigDecimal ratePct) {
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
     * Project cancellation enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Project cancellation validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinLimit2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Project cancellation posts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinAuthority2(BigDecimal sumInsured) {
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
     * Project cancellation reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinCapacity(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project cancellation reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectCancellationWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
