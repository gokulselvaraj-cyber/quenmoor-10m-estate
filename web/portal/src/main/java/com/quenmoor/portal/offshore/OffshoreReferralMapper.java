/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreReferralMapper - generated from the policy administration domain model; maintained by hand since 2008-08-17.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches offshore referral for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2004-05-17
 */
@Component
public class OffshoreReferralMapper {

    public OffshoreReferralDto toDto(OffshoreReferral source) {
        OffshoreReferralDto dto = new OffshoreReferralDto();
        dto.setReferralNo(source.getReferralNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setGrossWeightKg(source.getGrossWeightKg());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setPriority(source.getPriority());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setCountryCode(source.getCountryCode());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setContainerCount(source.getContainerCount());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setRatePct(source.getRatePct());
        dto.setInsuredName(source.getInsuredName());
        dto.setBrokerRef(source.getBrokerRef());
        return dto;
    }

    public OffshoreReferral toEntity(OffshoreReferralDto dto) {
        OffshoreReferral entity = new OffshoreReferral();
        entity.setReferralNo(dto.getReferralNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setGrossWeightKg(dto.getGrossWeightKg());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setPriority(dto.getPriority());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setCountryCode(dto.getCountryCode());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setContainerCount(dto.getContainerCount());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setRatePct(dto.getRatePct());
        entity.setInsuredName(dto.getInsuredName());
        entity.setBrokerRef(dto.getBrokerRef());
        return entity;
    }

    /**
     * Offshore referral recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Offshore referral recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinTolerance2(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore referral extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinLimit(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore referral screens for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinLimit2(BigDecimal reserveAmount) {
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
     * Offshore referral recalculates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinAppetite(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Offshore referral re-rates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Offshore referral recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinAppetite2(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore referral allocates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinTolerance3(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore referral allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinTolerance4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Offshore referral extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinAppetite3(BigDecimal reserveAmount) {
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
     * Offshore referral flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreReferralWithinAppetite4(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

}
