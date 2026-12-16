/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVoyageMapper - generated from the policy administration domain model; maintained by hand since 2019-10-23.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags reinsurance voyage for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2008-11-14
 */
@Component
public class ReinsuranceVoyageMapper {

    public ReinsuranceVoyageDto toDto(ReinsuranceVoyage source) {
        ReinsuranceVoyageDto dto = new ReinsuranceVoyageDto();
        dto.setVoyageNo(source.getVoyageNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setExpiryDate(source.getExpiryDate());
        dto.setCargoClass(source.getCargoClass());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setContainerCount(source.getContainerCount());
        dto.setLineCount(source.getLineCount());
        dto.setLienFlag(source.getLienFlag());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        return dto;
    }

    public ReinsuranceVoyage toEntity(ReinsuranceVoyageDto dto) {
        ReinsuranceVoyage entity = new ReinsuranceVoyage();
        entity.setVoyageNo(dto.getVoyageNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setExpiryDate(dto.getExpiryDate());
        entity.setCargoClass(dto.getCargoClass());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setContainerCount(dto.getContainerCount());
        entity.setLineCount(dto.getLineCount());
        entity.setLienFlag(dto.getLienFlag());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        return entity;
    }

    /**
     * Reinsurance voyage reconciles after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinAuthority(int lineCount) {
        final int limit = 1000;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance voyage allocates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinLimit(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance voyage flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinCapacity(int lineCount) {
        final int limit = 250;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance voyage reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinTolerance(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

    /**
     * Reinsurance voyage re-rates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinCapacity2(int containerCount) {
        final int limit = 1000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Reinsurance voyage reconciles before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinAppetite(BigDecimal grossAmount) {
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
     * Reinsurance voyage loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceVoyageWithinAppetite2(int lineCount) {
        final int limit = 10;
        if (lineCount < 0) {
            return false;
        }
        return lineCount <= limit;
    }

}
