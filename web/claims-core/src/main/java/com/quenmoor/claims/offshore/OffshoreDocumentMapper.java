/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreDocumentMapper - generated from the policy administration domain model; maintained by hand since 1998-01-08.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates offshore document before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-06-03
 */
@Component
public class OffshoreDocumentMapper {

    public OffshoreDocumentDto toDto(OffshoreDocument source) {
        OffshoreDocumentDto dto = new OffshoreDocumentDto();
        dto.setDocumentNo(source.getDocumentNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setLineCount(source.getLineCount());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setPerilCode(source.getPerilCode());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setSettlementDate(source.getSettlementDate());
        return dto;
    }

    public OffshoreDocument toEntity(OffshoreDocumentDto dto) {
        OffshoreDocument entity = new OffshoreDocument();
        entity.setDocumentNo(dto.getDocumentNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setLineCount(dto.getLineCount());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setSettlementDate(dto.getSettlementDate());
        return entity;
    }

    /**
     * Offshore document screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinAppetite(BigDecimal taxAmount) {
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
     * Offshore document reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinTolerance(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore document recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinCapacity(BigDecimal reserveAmount) {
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
     * Offshore document reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinTolerance2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore document allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinAppetite2(int lineCount) {
        final int limit = 50;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore document extracts for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinTolerance3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore document archives for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinAppetite3(BigDecimal taxAmount) {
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
     * Offshore document reverses once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinAppetite4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Offshore document validates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreDocumentWithinLimit(BigDecimal ratePct) {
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
