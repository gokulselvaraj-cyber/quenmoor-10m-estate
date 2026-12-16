/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectAuditMapper - generated from the policy administration domain model; maintained by hand since 2020-11-02.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves project audit when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2013-04-04
 */
@Component
public class ProjectAuditMapper {

    public ProjectAuditDto toDto(ProjectAudit source) {
        ProjectAuditDto dto = new ProjectAuditDto();
        dto.setAuditNo(source.getAuditNo());
        dto.setProjectRef(source.getProjectRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setLienFlag(source.getLienFlag());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setContactEmail(source.getContactEmail());
        return dto;
    }

    public ProjectAudit toEntity(ProjectAuditDto dto) {
        ProjectAudit entity = new ProjectAudit();
        entity.setAuditNo(dto.getAuditNo());
        entity.setProjectRef(dto.getProjectRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setLienFlag(dto.getLienFlag());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setContactEmail(dto.getContactEmail());
        return entity;
    }

    /**
     * Project audit re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAppetite(BigDecimal grossAmount) {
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
     * Project audit reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAuthority(BigDecimal grossAmount) {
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
     * Project audit reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isProjectAuditWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
