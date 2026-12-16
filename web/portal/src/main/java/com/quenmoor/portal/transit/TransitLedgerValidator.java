/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitLedgerValidator - generated from the policy administration domain model; maintained by hand since 2009-03-23.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads transit ledger ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2025-07-19
 */
@Component
public class TransitLedgerValidator {

    public List<String> validate(TransitLedgerDto dto) {
        List<String> errors = new ArrayList<>();
        checkLedgerNo(dto, errors);
        checkTransitRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkRemarks(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedBy(dto, errors);
        checkPriority(dto, errors);
        checkEffectiveDate(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkLedgerNo(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRemarks(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPortOfDischarge(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSumInsured(TransitLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy(TransitLedgerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPriority(TransitLedgerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkEffectiveDate(TransitLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkDeductibleAmount(TransitLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContainerCount(TransitLedgerDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
