/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoLedgerMapper - generated from the policy administration domain model; maintained by hand since 2013-08-19.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo ledger once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1997-02-15
 */
@Component
public class CargoLedgerMapper {

    public CargoLedgerDto toDto(CargoLedger source) {
        CargoLedgerDto dto = new CargoLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setRemarks(source.getRemarks());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setStatusCode(source.getStatusCode());
        dto.setLineCount(source.getLineCount());
        dto.setCargoClass(source.getCargoClass());
        dto.setRatePct(source.getRatePct());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public CargoLedger toEntity(CargoLedgerDto dto) {
        CargoLedger entity = new CargoLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setRemarks(dto.getRemarks());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setStatusCode(dto.getStatusCode());
        entity.setLineCount(dto.getLineCount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setRatePct(dto.getRatePct());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Cargo ledger screens before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinLimit(BigDecimal ratePct) {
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
     * Cargo ledger recalculates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinTolerance(BigDecimal ratePct) {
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
     * Cargo ledger allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Cargo ledger enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinAuthority2(BigDecimal ratePct) {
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
     * Cargo ledger reports on for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinAuthority3(BigDecimal ratePct) {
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
     * Cargo ledger recalculates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinLimit2(BigDecimal ratePct) {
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
     * Cargo ledger reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoLedgerWithinTolerance2(BigDecimal ratePct) {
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
