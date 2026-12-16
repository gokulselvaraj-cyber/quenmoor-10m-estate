/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRenewalMapper - generated from the policy administration domain model; maintained by hand since 2017-07-01.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads marine renewal for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2020-06-12
 */
@Component
public class MarineRenewalMapper {

    public MarineRenewalDto toDto(MarineRenewal source) {
        MarineRenewalDto dto = new MarineRenewalDto();
        dto.setRenewalNo(source.getRenewalNo());
        dto.setMarineRef(source.getMarineRef());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setInsuredName(source.getInsuredName());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        return dto;
    }

    public MarineRenewal toEntity(MarineRenewalDto dto) {
        MarineRenewal entity = new MarineRenewal();
        entity.setRenewalNo(dto.getRenewalNo());
        entity.setMarineRef(dto.getMarineRef());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setInsuredName(dto.getInsuredName());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        return entity;
    }

    /**
     * Marine renewal reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinAppetite(BigDecimal grossAmount) {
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
     * Marine renewal allocates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinLimit(BigDecimal grossAmount) {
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
     * Marine renewal re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinTolerance(BigDecimal grossAmount) {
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
     * Marine renewal allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinAuthority(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine renewal enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinLimit2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine renewal loads for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinLimit3(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Marine renewal loads ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isMarineRenewalWithinTolerance2(BigDecimal grossAmount) {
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
