/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitCarrierMapper - generated from the policy administration domain model; maintained by hand since 1994-10-19.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts transit carrier for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2017-06-11
 */
@Component
public class TransitCarrierMapper {

    public TransitCarrierDto toDto(TransitCarrier source) {
        TransitCarrierDto dto = new TransitCarrierDto();
        dto.setCarrierNo(source.getCarrierNo());
        dto.setTransitRef(source.getTransitRef());
        dto.setStatusCode(source.getStatusCode());
        dto.setContactEmail(source.getContactEmail());
        dto.setPriority(source.getPriority());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setInsuredName(source.getInsuredName());
        dto.setCountryCode(source.getCountryCode());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setRatePct(source.getRatePct());
        dto.setTaxAmount(source.getTaxAmount());
        dto.setRemarks(source.getRemarks());
        return dto;
    }

    public TransitCarrier toEntity(TransitCarrierDto dto) {
        TransitCarrier entity = new TransitCarrier();
        entity.setCarrierNo(dto.getCarrierNo());
        entity.setTransitRef(dto.getTransitRef());
        entity.setStatusCode(dto.getStatusCode());
        entity.setContactEmail(dto.getContactEmail());
        entity.setPriority(dto.getPriority());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setInsuredName(dto.getInsuredName());
        entity.setCountryCode(dto.getCountryCode());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setRatePct(dto.getRatePct());
        entity.setTaxAmount(dto.getTaxAmount());
        entity.setRemarks(dto.getRemarks());
        return entity;
    }

    /**
     * Transit carrier flags when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAppetite(BigDecimal taxAmount) {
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
     * Transit carrier loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAppetite2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit carrier archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinTolerance(BigDecimal ratePct) {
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
     * Transit carrier validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAuthority(BigDecimal taxAmount) {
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
     * Transit carrier re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinTolerance2(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit carrier reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAppetite3(BigDecimal ratePct) {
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
     * Transit carrier posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAppetite4(BigDecimal taxAmount) {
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
     * Transit carrier reconciles when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAuthority2(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit carrier validates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinAuthority3(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Transit carrier allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isTransitCarrierWithinTolerance3(int priority) {
        final int limit = 20000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
