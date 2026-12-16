/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandCessionMapper - generated from the policy administration domain model; maintained by hand since 2005-12-13.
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
 * Component that posts inland cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2014-02-26
 */
@Component
public class InlandCessionMapper {

    public InlandCessionDto toDto(InlandCession source) {
        InlandCessionDto dto = new InlandCessionDto();
        dto.setCessionNo(source.getCessionNo());
        dto.setInlandRef(source.getInlandRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setStatusCode(source.getStatusCode());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setRatePct(source.getRatePct());
        dto.setInsuredName(source.getInsuredName());
        dto.setUpdatedTs(source.getUpdatedTs());
        return dto;
    }

    public InlandCession toEntity(InlandCessionDto dto) {
        InlandCession entity = new InlandCession();
        entity.setCessionNo(dto.getCessionNo());
        entity.setInlandRef(dto.getInlandRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setStatusCode(dto.getStatusCode());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setRatePct(dto.getRatePct());
        entity.setInsuredName(dto.getInsuredName());
        entity.setUpdatedTs(dto.getUpdatedTs());
        return entity;
    }

    /**
     * Inland cession screens when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinTolerance(BigDecimal ratePct) {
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
     * Inland cession posts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinAppetite(BigDecimal ratePct) {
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
     * Inland cession validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinAppetite2(BigDecimal ratePct) {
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
     * Inland cession re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinAuthority(BigDecimal ratePct) {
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
     * Inland cession enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinCapacity(BigDecimal ratePct) {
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
     * Inland cession archives for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinLimit(BigDecimal ratePct) {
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
     * Inland cession reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinLimit2(BigDecimal ratePct) {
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
     * Inland cession allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinCapacity2(BigDecimal ratePct) {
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
     * Inland cession flags after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isInlandCessionWithinLimit3(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
