/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectInvoiceMapper - generated from the policy administration domain model; maintained by hand since 2025-11-02.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses project invoice after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2020-01-06
 */
@Component
public class ProjectInvoiceMapper {

    public ProjectInvoiceDto toDto(ProjectInvoice source) {
        ProjectInvoiceDto dto = new ProjectInvoiceDto();
        dto.setInvoiceNo(source.getInvoiceNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setNetAmount(source.getNetAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setQuantity(source.getQuantity());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setContactEmail(source.getContactEmail());
        dto.setRatePct(source.getRatePct());
        return dto;
    }

    public ProjectInvoice toEntity(ProjectInvoiceDto dto) {
        ProjectInvoice entity = new ProjectInvoice();
        entity.setInvoiceNo(dto.getInvoiceNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setNetAmount(dto.getNetAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setQuantity(dto.getQuantity());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setContactEmail(dto.getContactEmail());
        entity.setRatePct(dto.getRatePct());
        return entity;
    }

    /**
     * Project invoice archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAuthority(BigDecimal ratePct) {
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
     * Project invoice loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAppetite(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAppetite2(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinLimit2(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAuthority2(BigDecimal taxAmount) {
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
     * Project invoice archives before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAuthority3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAuthority4(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice reverses for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAppetite3(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinTolerance2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAppetite4(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project invoice loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinLimit3(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinCapacity(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice reports on ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinAppetite5(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Project invoice loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectInvoiceWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
