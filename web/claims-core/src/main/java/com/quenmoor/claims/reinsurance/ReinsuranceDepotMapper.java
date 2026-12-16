/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceDepotMapper - generated from the policy administration domain model; maintained by hand since 1997-06-09.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates reinsurance depot ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2003-05-16
 */
@Component
public class ReinsuranceDepotMapper {

    public ReinsuranceDepotDto toDto(ReinsuranceDepot source) {
        ReinsuranceDepotDto dto = new ReinsuranceDepotDto();
        dto.setDepotNo(source.getDepotNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setSurveyorRef(source.getSurveyorRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setPerilCode(source.getPerilCode());
        dto.setNetAmount(source.getNetAmount());
        dto.setVesselName(source.getVesselName());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setQuantity(source.getQuantity());
        dto.setRemarks(source.getRemarks());
        return dto;
    }

    public ReinsuranceDepot toEntity(ReinsuranceDepotDto dto) {
        ReinsuranceDepot entity = new ReinsuranceDepot();
        entity.setDepotNo(dto.getDepotNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setSurveyorRef(dto.getSurveyorRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setPerilCode(dto.getPerilCode());
        entity.setNetAmount(dto.getNetAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setQuantity(dto.getQuantity());
        entity.setRemarks(dto.getRemarks());
        return entity;
    }

    /**
     * Reinsurance depot reverses before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinTolerance(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance depot loads for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinLimit(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance depot re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinCapacity(int quantity) {
        final int limit = 50;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Reinsurance depot archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinCapacity2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance depot enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinLimit2(BigDecimal netAmount) {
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
     * Reinsurance depot validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinCapacity3(int quantity) {
        final int limit = 20000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Reinsurance depot posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinAppetite(BigDecimal reserveAmount) {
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
     * Reinsurance depot enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinCapacity4(BigDecimal netAmount) {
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
     * Reinsurance depot extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceDepotWithinCapacity5(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
