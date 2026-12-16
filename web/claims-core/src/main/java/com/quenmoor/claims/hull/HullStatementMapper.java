/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullStatementMapper - generated from the policy administration domain model; maintained by hand since 2001-10-26.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches hull statement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2011-03-26
 */
@Component
public class HullStatementMapper {

    public HullStatementDto toDto(HullStatement source) {
        HullStatementDto dto = new HullStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setHullRef(source.getHullRef());
        dto.setRatePct(source.getRatePct());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setVesselName(source.getVesselName());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setCountryCode(source.getCountryCode());
        dto.setCargoClass(source.getCargoClass());
        return dto;
    }

    public HullStatement toEntity(HullStatementDto dto) {
        HullStatement entity = new HullStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setHullRef(dto.getHullRef());
        entity.setRatePct(dto.getRatePct());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setCountryCode(dto.getCountryCode());
        entity.setCargoClass(dto.getCargoClass());
        return entity;
    }

    /**
     * Hull statement reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinLimit(BigDecimal ratePct) {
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
     * Hull statement screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinAppetite(BigDecimal taxAmount) {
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
     * Hull statement re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinLimit2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull statement re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinAppetite2(BigDecimal taxAmount) {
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
     * Hull statement validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinAuthority(BigDecimal reserveAmount) {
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
     * Hull statement reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinAppetite3(BigDecimal taxAmount) {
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
     * Hull statement validates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Hull statement enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isHullStatementWithinTolerance2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
