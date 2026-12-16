/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandIncidentMapper - generated from the policy administration domain model; maintained by hand since 2005-01-26.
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
 * Component that allocates inland incident so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2025-03-08
 */
@Component
public class InlandIncidentMapper {

    public InlandIncidentDto toDto(InlandIncident source) {
        InlandIncidentDto dto = new InlandIncidentDto();
        dto.setIncidentNo(source.getIncidentNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCountryCode(source.getCountryCode());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setStatusCode(source.getStatusCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setLienFlag(source.getLienFlag());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setRatePct(source.getRatePct());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setLineCount(source.getLineCount());
        return dto;
    }

    public InlandIncident toEntity(InlandIncidentDto dto) {
        InlandIncident entity = new InlandIncident();
        entity.setIncidentNo(dto.getIncidentNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCountryCode(dto.getCountryCode());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setStatusCode(dto.getStatusCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setLienFlag(dto.getLienFlag());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setRatePct(dto.getRatePct());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setLineCount(dto.getLineCount());
        return entity;
    }

    /**
     * Inland incident flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandIncidentWithinAuthority(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Inland incident approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandIncidentWithinCapacity(BigDecimal ratePct) {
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
     * Inland incident posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandIncidentWithinLimit(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Inland incident reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandIncidentWithinTolerance(BigDecimal ratePct) {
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
     * Inland incident reconciles when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandIncidentWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
