/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceSlipMapper - generated from the policy administration domain model; maintained by hand since 2017-01-21.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts reinsurance slip for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2013-01-20
 */
@Component
public class ReinsuranceSlipMapper {

    public ReinsuranceSlipDto toDto(ReinsuranceSlip source) {
        ReinsuranceSlipDto dto = new ReinsuranceSlipDto();
        dto.setSlipNo(source.getSlipNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setPerilCode(source.getPerilCode());
        dto.setCargoClass(source.getCargoClass());
        dto.setContactEmail(source.getContactEmail());
        dto.setReserveAmount(source.getReserveAmount());
        dto.setVesselName(source.getVesselName());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setContainerCount(source.getContainerCount());
        return dto;
    }

    public ReinsuranceSlip toEntity(ReinsuranceSlipDto dto) {
        ReinsuranceSlip entity = new ReinsuranceSlip();
        entity.setSlipNo(dto.getSlipNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCargoClass(dto.getCargoClass());
        entity.setContactEmail(dto.getContactEmail());
        entity.setReserveAmount(dto.getReserveAmount());
        entity.setVesselName(dto.getVesselName());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setContainerCount(dto.getContainerCount());
        return entity;
    }

    /**
     * Reinsurance slip enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinTolerance(BigDecimal grossAmount) {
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
     * Reinsurance slip approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance slip loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinTolerance2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance slip reverses for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinLimit(BigDecimal grossAmount) {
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
     * Reinsurance slip re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinAuthority2(BigDecimal reserveAmount) {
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
     * Reinsurance slip archives after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinAuthority3(BigDecimal reserveAmount) {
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
     * Reinsurance slip approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinTolerance3(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance slip enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinAppetite(BigDecimal grossAmount) {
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
     * Reinsurance slip enriches for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceSlipWithinCapacity(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
