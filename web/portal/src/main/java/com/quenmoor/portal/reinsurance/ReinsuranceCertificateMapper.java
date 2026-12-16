/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceCertificateMapper - generated from the policy administration domain model; maintained by hand since 2004-11-26.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates reinsurance certificate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-03-06
 */
@Component
public class ReinsuranceCertificateMapper {

    public ReinsuranceCertificateDto toDto(ReinsuranceCertificate source) {
        ReinsuranceCertificateDto dto = new ReinsuranceCertificateDto();
        dto.setCertificateNo(source.getCertificateNo());
        dto.setReinsuranceRef(source.getReinsuranceRef());
        dto.setLineCount(source.getLineCount());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setSumInsured(source.getSumInsured());
        dto.setCreatedTs(source.getCreatedTs());
        dto.setRatePct(source.getRatePct());
        dto.setPriority(source.getPriority());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        return dto;
    }

    public ReinsuranceCertificate toEntity(ReinsuranceCertificateDto dto) {
        ReinsuranceCertificate entity = new ReinsuranceCertificate();
        entity.setCertificateNo(dto.getCertificateNo());
        entity.setReinsuranceRef(dto.getReinsuranceRef());
        entity.setLineCount(dto.getLineCount());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCreatedTs(dto.getCreatedTs());
        entity.setRatePct(dto.getRatePct());
        entity.setPriority(dto.getPriority());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        return entity;
    }

    /**
     * Reinsurance certificate loads before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinLimit(BigDecimal ratePct) {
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
     * Reinsurance certificate re-rates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinAppetite(BigDecimal sumInsured) {
        if (sumInsured == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (sumInsured.signum() < 0) {
            return false;
        }
        return sumInsured.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance certificate extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinAppetite2(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance certificate re-rates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinTolerance(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance certificate reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinCapacity(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance certificate reverses so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinCapacity2(BigDecimal ratePct) {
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
     * Reinsurance certificate validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinAuthority(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Reinsurance certificate flags for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinAppetite3(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Reinsurance certificate extracts ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isReinsuranceCertificateWithinLimit2(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

}
