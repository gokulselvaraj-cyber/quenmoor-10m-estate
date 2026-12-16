/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandRetrocessionMapper - generated from the policy administration domain model; maintained by hand since 2022-11-14.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland retrocession for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2017-08-05
 */
@Component
public class InlandRetrocessionMapper {

    public InlandRetrocessionDto toDto(InlandRetrocession source) {
        InlandRetrocessionDto dto = new InlandRetrocessionDto();
        dto.setRetrocessionNo(source.getRetrocessionNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setContactEmail(source.getContactEmail());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setLienFlag(source.getLienFlag());
        dto.setVesselName(source.getVesselName());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setSumInsured(source.getSumInsured());
        return dto;
    }

    public InlandRetrocession toEntity(InlandRetrocessionDto dto) {
        InlandRetrocession entity = new InlandRetrocession();
        entity.setRetrocessionNo(dto.getRetrocessionNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setLienFlag(dto.getLienFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setSumInsured(dto.getSumInsured());
        return entity;
    }

    /**
     * Inland retrocession loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinAuthority(BigDecimal ratePct) {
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
     * Inland retrocession allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinLimit(BigDecimal sumInsured) {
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
     * Inland retrocession approves ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinAuthority2(BigDecimal sumInsured) {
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
     * Inland retrocession archives for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Inland retrocession enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinLimit2(BigDecimal sumInsured) {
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
     * Inland retrocession approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Inland retrocession screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandRetrocessionWithinAuthority3(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
