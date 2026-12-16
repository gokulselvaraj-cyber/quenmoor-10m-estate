/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageJournalMapper - generated from the policy administration domain model; maintained by hand since 2008-04-05.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches storage journal for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2001-09-28
 */
@Component
public class StorageJournalMapper {

    public StorageJournalDto toDto(StorageJournal source) {
        StorageJournalDto dto = new StorageJournalDto();
        dto.setJournalNo(source.getJournalNo());
        dto.setStorageRef(source.getStorageRef());
        dto.setSettlementDate(source.getSettlementDate());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setRemarks(source.getRemarks());
        dto.setLienFlag(source.getLienFlag());
        dto.setPortOfLoading(source.getPortOfLoading());
        dto.setGrossAmount(source.getGrossAmount());
        dto.setCargoClass(source.getCargoClass());
        dto.setInsuredName(source.getInsuredName());
        dto.setStatusCode(source.getStatusCode());
        dto.setSurveyorRef(source.getSurveyorRef());
        return dto;
    }

    public StorageJournal toEntity(StorageJournalDto dto) {
        StorageJournal entity = new StorageJournal();
        entity.setJournalNo(dto.getJournalNo());
        entity.setStorageRef(dto.getStorageRef());
        entity.setSettlementDate(dto.getSettlementDate());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setRemarks(dto.getRemarks());
        entity.setLienFlag(dto.getLienFlag());
        entity.setPortOfLoading(dto.getPortOfLoading());
        entity.setGrossAmount(dto.getGrossAmount());
        entity.setCargoClass(dto.getCargoClass());
        entity.setInsuredName(dto.getInsuredName());
        entity.setStatusCode(dto.getStatusCode());
        entity.setSurveyorRef(dto.getSurveyorRef());
        return entity;
    }

    /**
     * Storage journal approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageJournalWithinAuthority(BigDecimal grossAmount) {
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
     * Storage journal loads for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageJournalWithinAppetite(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage journal recalculates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageJournalWithinAppetite2(BigDecimal grossAmount) {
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
     * Storage journal flags for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageJournalWithinCapacity(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

    /**
     * Storage journal re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isStorageJournalWithinAuthority2(BigDecimal grossAmount) {
        if (grossAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (grossAmount.signum() < 0) {
            return false;
        }
        return grossAmount.compareTo(limit) <= 0;
    }

}
