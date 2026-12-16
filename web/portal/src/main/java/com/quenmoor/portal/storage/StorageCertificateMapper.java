/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCertificateMapper - generated from the policy administration domain model; maintained by hand since 2020-10-09.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads storage certificate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2012-05-14
 */
@Component
public class StorageCertificateMapper {

    public StorageCertificateDto toDto(StorageCertificate source) {
        StorageCertificateDto dto = new StorageCertificateDto();
        dto.setCertificateNo(source.getCertificateNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setContactEmail(source.getContactEmail());
        dto.setSumInsured(source.getSumInsured());
        dto.setCancelledFlag(source.getCancelledFlag());
        dto.setPortOfDischarge(source.getPortOfDischarge());
        dto.setDeductibleAmount(source.getDeductibleAmount());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setStatusCode(source.getStatusCode());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setPerilCode(source.getPerilCode());
        dto.setCurrencyCode(source.getCurrencyCode());
        return dto;
    }

    public StorageCertificate toEntity(StorageCertificateDto dto) {
        StorageCertificate entity = new StorageCertificate();
        entity.setCertificateNo(dto.getCertificateNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setContactEmail(dto.getContactEmail());
        entity.setSumInsured(dto.getSumInsured());
        entity.setCancelledFlag(dto.getCancelledFlag());
        entity.setPortOfDischarge(dto.getPortOfDischarge());
        entity.setDeductibleAmount(dto.getDeductibleAmount());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setStatusCode(dto.getStatusCode());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setPerilCode(dto.getPerilCode());
        entity.setCurrencyCode(dto.getCurrencyCode());
        return entity;
    }

    /**
     * Storage certificate flags for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinAuthority(BigDecimal sumInsured) {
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
     * Storage certificate reports on once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinLimit(BigDecimal deductibleAmount) {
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
     * Storage certificate reverses when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinAppetite(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage certificate reconciles for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinAppetite2(BigDecimal sumInsured) {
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
     * Storage certificate posts for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinAppetite3(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage certificate screens for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageCertificateWithinTolerance(BigDecimal deductibleAmount) {
        if (deductibleAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (deductibleAmount.signum() < 0) {
            return false;
        }
        return deductibleAmount.compareTo(limit) <= 0;
    }

}
