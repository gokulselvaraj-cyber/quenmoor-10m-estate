/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDepotMapper - generated from the policy administration domain model; maintained by hand since 2025-03-26.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts broker depot for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1998-09-23
 */
@Component
public class BrokerDepotMapper {

    public BrokerDepotDto toDto(BrokerDepot source) {
        BrokerDepotDto dto = new BrokerDepotDto();
        dto.setDepotNo(source.getDepotNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setLineCount(source.getLineCount());
        dto.setRemarks(source.getRemarks());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setNetAmount(source.getNetAmount());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        return dto;
    }

    public BrokerDepot toEntity(BrokerDepotDto dto) {
        BrokerDepot entity = new BrokerDepot();
        entity.setDepotNo(dto.getDepotNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setLineCount(dto.getLineCount());
        entity.setRemarks(dto.getRemarks());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setNetAmount(dto.getNetAmount());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        return entity;
    }

    /**
     * Broker depot recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinTolerance(BigDecimal netAmount) {
        if (netAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (netAmount.signum() < 0) {
            return false;
        }
        return netAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker depot allocates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinAppetite(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker depot flags once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinAppetite2(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker depot allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinAuthority(BigDecimal netAmount) {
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
     * Broker depot validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinTolerance2(BigDecimal netAmount) {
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
     * Broker depot reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinAppetite3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker depot archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker depot recalculates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinAppetite4(int lineCount) {
        final int limit = 20000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker depot extracts before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinTolerance3(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Broker depot approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerDepotWithinTolerance4(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
