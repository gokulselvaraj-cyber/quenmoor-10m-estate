/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRenewalMapper - generated from the policy administration domain model; maintained by hand since 1994-11-25.
 */
package com.quenmoor.portal.reinsurance;

import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance renewal for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2015-12-07
 */
@Component
public class ReinsuranceRenewalMapper {

    public ReinsuranceRenewalDto toDto(ReinsuranceRenewal source) {
        ReinsuranceRenewalDto dto = new ReinsuranceRenewalDto();
        dto.setRenewalNo(source.getRenewalNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setContainerCount(source.getContainerCount());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setEffectiveDate(source.getEffectiveDate());
        dto.setCurrencyCode(source.getCurrencyCode());
        dto.setVesselName(source.getVesselName());
        dto.setLienFlag(source.getLienFlag());
        dto.setBrokerRef(source.getBrokerRef());
        return dto;
    }

    public ReinsuranceRenewal toEntity(ReinsuranceRenewalDto dto) {
        ReinsuranceRenewal entity = new ReinsuranceRenewal();
        entity.setRenewalNo(dto.getRenewalNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setContainerCount(dto.getContainerCount());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setEffectiveDate(dto.getEffectiveDate());
        entity.setCurrencyCode(dto.getCurrencyCode());
        entity.setVesselName(dto.getVesselName());
        entity.setLienFlag(dto.getLienFlag());
        entity.setBrokerRef(dto.getBrokerRef());
        return entity;
    }

    /**
     * Reinsurance renewal validates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRenewalWithinAuthority(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance renewal extracts after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRenewalWithinCapacity(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance renewal enriches once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRenewalWithinLimit(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance renewal enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRenewalWithinTolerance(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance renewal allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceRenewalWithinTolerance2(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

}
