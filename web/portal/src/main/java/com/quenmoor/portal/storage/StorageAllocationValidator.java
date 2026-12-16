/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageAllocationValidator - generated from the policy administration domain model; maintained by hand since 2004-11-25.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags storage allocation so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2020-11-19
 */
@Component
public class StorageAllocationValidator {

    public List<String> validate(StorageAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkStorageRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVoyageRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkInsuredName(dto, errors);
        checkNetAmount(dto, errors);
        checkRatePct(dto, errors);
        checkExpiryDate(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkAllocationNo(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(StorageAllocationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossWeightKg(StorageAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVoyageRef(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount(StorageAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSurveyorRef(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkNetAmount(StorageAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRatePct(StorageAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkExpiryDate(StorageAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSettlementDate(StorageAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName2(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkInsuredName3(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVoyageRef2(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(StorageAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossWeightKg2(StorageAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSurveyorRef2(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkStorageRef2(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkAllocationNo2(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(StorageAllocationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef3(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate2(StorageAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSurveyorRef3(StorageAllocationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
