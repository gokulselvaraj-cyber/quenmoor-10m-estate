/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDocumentMapper - generated from the policy administration domain model; maintained by hand since 2015-03-05.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives project document for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2008-07-05
 */
@Component
public class ProjectDocumentMapper {

    public ProjectDocumentDto toDto(ProjectDocument source) {
        ProjectDocumentDto dto = new ProjectDocumentDto();
        dto.setDocumentNo(source.getDocumentNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSumInsured(source.getSumInsured());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setNetAmount(source.getNetAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setInsuredName(source.getInsuredName());
        dto.setRemarks(source.getRemarks());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setQuantity(source.getQuantity());
        return dto;
    }

    public ProjectDocument toEntity(ProjectDocumentDto dto) {
        ProjectDocument entity = new ProjectDocument();
        entity.setDocumentNo(dto.getDocumentNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setNetAmount(dto.getNetAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setInsuredName(dto.getInsuredName());
        entity.setRemarks(dto.getRemarks());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setQuantity(dto.getQuantity());
        return entity;
    }

    /**
     * Project document posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinLimit(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project document loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinLimit2(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project document recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinAuthority(BigDecimal taxAmount) {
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
     * Project document loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinCapacity(int quantity) {
        final int limit = 250;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Project document extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinAppetite(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Project document re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinAppetite2(BigDecimal netAmount) {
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
     * Project document flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Project document allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectDocumentWithinTolerance2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
