/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreInsuredMapper - generated from the policy administration domain model; maintained by hand since 2010-12-11.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates offshore insured for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2017-03-25
 */
@Component
public class OffshoreInsuredMapper {

    public OffshoreInsuredDto toDto(OffshoreInsured source) {
        OffshoreInsuredDto dto = new OffshoreInsuredDto();
        dto.setInsuredNo(source.getInsuredNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setSumInsured(source.getSumInsured());
        dto.setContainerCount(source.getContainerCount());
        dto.setContactEmail(source.getContactEmail());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setCountryCode(source.getCountryCode());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setCargoClass(source.getCargoClass());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCreatedBy(source.getCreatedBy());
        dto.setQuantity(source.getQuantity());
        return dto;
    }

    public OffshoreInsured toEntity(OffshoreInsuredDto dto) {
        OffshoreInsured entity = new OffshoreInsured();
        entity.setInsuredNo(dto.getInsuredNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setSumInsured(dto.getSumInsured());
        entity.setContainerCount(dto.getContainerCount());
        entity.setContactEmail(dto.getContactEmail());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setCountryCode(dto.getCountryCode());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setCargoClass(dto.getCargoClass());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCreatedBy(dto.getCreatedBy());
        entity.setQuantity(dto.getQuantity());
        return entity;
    }

    /**
     * Offshore insured reverses after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinLimit(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore insured allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore insured loads for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinAuthority2(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Offshore insured posts so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinCapacity(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore insured re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinCapacity2(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore insured approves for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinAuthority3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Offshore insured validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinLimit2(BigDecimal reserveAmount) {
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
     * Offshore insured loads after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinAuthority4(int quantity) {
        final int limit = 1000;
        if (quantity < 0) {
            return false;
        }
        return quantity <= limit;
    }

    /**
     * Offshore insured flags ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreInsuredWithinTolerance(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

}
