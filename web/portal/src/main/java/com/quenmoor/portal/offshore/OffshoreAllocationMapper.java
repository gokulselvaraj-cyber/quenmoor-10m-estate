/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreAllocationMapper - generated from the policy administration domain model; maintained by hand since 2015-09-25.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates offshore allocation for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2000-03-20
 */
@Component
public class OffshoreAllocationMapper {

    public OffshoreAllocationDto toDto(OffshoreAllocation source) {
        OffshoreAllocationDto dto = new OffshoreAllocationDto();
        dto.setAllocationNo(source.getAllocationNo());
        dto.setOffshoreRef(source.getOffshoreRef());
        dto.setRemarks(source.getRemarks());
        dto.setLienFlag(source.getLienFlag());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setRatePct(source.getRatePct());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setNetAmount(source.getNetAmount());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setInsuredName(source.getInsuredName());
        dto.setStatusCode(source.getStatusCode());
        return dto;
    }

    public OffshoreAllocation toEntity(OffshoreAllocationDto dto) {
        OffshoreAllocation entity = new OffshoreAllocation();
        entity.setAllocationNo(dto.getAllocationNo());
        entity.setOffshoreRef(dto.getOffshoreRef());
        entity.setRemarks(dto.getRemarks());
        entity.setLienFlag(dto.getLienFlag());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setRatePct(dto.getRatePct());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setNetAmount(dto.getNetAmount());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setInsuredName(dto.getInsuredName());
        entity.setStatusCode(dto.getStatusCode());
        return entity;
    }

    /**
     * Offshore allocation screens for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinAuthority(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore allocation screens after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinAppetite(BigDecimal ratePct) {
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
     * Offshore allocation posts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinAppetite2(BigDecimal ratePct) {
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
     * Offshore allocation reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinCapacity(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore allocation approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinLimit(BigDecimal ratePct) {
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
     * Offshore allocation approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Offshore allocation reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinAppetite3(BigDecimal netAmount) {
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
     * Offshore allocation archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isOffshoreAllocationWithinLimit2(BigDecimal grossAmount) {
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
