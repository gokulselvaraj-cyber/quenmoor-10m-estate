/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageClauseValidator - generated from the policy administration domain model; maintained by hand since 2014-04-10.
 */
package com.quenmoor.claims.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts storage clause for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 1994-07-27
 */
@Component
public class StorageClauseValidator {

    public List<String> validate(StorageClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkStorageRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkQuantity(dto, errors);
        checkInsuredName(dto, errors);
        checkLienFlag(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPriority(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkClauseNo(StorageClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageClauseDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg(StorageClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuantity(StorageClauseDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInsuredName(StorageClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLienFlag(StorageClauseDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs(StorageClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCurrencyCode(StorageClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPortOfLoading(StorageClauseDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag(StorageClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(StorageClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPriority(StorageClauseDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkSurveyorRef(StorageClauseDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(StorageClauseDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
