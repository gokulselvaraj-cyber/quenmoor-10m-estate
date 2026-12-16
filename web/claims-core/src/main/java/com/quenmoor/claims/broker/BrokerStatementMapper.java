/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerStatementMapper - generated from the policy administration domain model; maintained by hand since 2013-11-02.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts broker statement for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2001-09-03
 */
@Component
public class BrokerStatementMapper {

    public BrokerStatementDto toDto(BrokerStatement source) {
        BrokerStatementDto dto = new BrokerStatementDto();
        dto.setStatementNo(source.getStatementNo());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setRatePct(source.getRatePct());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public BrokerStatement toEntity(BrokerStatementDto dto) {
        BrokerStatement entity = new BrokerStatement();
        entity.setStatementNo(dto.getStatementNo());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setRatePct(dto.getRatePct());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Broker statement reports on when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinCapacity(BigDecimal grossAmount) {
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
     * Broker statement screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinLimit(BigDecimal reserveAmount) {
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
     * Broker statement posts when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinLimit2(BigDecimal reserveAmount) {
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
     * Broker statement reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinAppetite(BigDecimal grossAmount) {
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
     * Broker statement archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinAppetite2(BigDecimal reserveAmount) {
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
     * Broker statement reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinCapacity2(BigDecimal grossAmount) {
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
     * Broker statement approves when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinCapacity3(BigDecimal reserveAmount) {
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
     * Broker statement recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinTolerance(BigDecimal ratePct) {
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
     * Broker statement approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerStatementWithinLimit3(BigDecimal ratePct) {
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
