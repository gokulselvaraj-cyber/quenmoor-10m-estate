/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageStatementValidator - generated from the policy administration domain model; maintained by hand since 2021-07-03.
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
 * Component that validates storage statement ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2016-09-03
 */
@Component
public class StorageStatementValidator {

    public List<String> validate(StorageStatementDto dto) {
        List<String> errors = new ArrayList<>();
        checkStatementNo(dto, errors);
        checkStorageRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        checkSumInsured(dto, errors);
        checkVesselName(dto, errors);
        checkInsuredName(dto, errors);
        checkVoyageRef(dto, errors);
        checkStatusCode(dto, errors);
        checkPriority(dto, errors);
        checkCreatedBy(dto, errors);
        return errors;
    }

    private void checkStatementNo(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkUpdatedTs(StorageStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate(StorageStatementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName(StorageStatementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName(StorageStatementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVoyageRef(StorageStatementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkPriority(StorageStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedBy(StorageStatementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatementNo2(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkUpdatedTs2(StorageStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured3(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName2(StorageStatementDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStatementNo3(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkSumInsured4(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkInsuredName2(StorageStatementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs3(StorageStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate2(StorageStatementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate3(StorageStatementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured5(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkUpdatedTs4(StorageStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority2(StorageStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatementNo4(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs5(StorageStatementDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured6(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy2(StorageStatementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedBy3(StorageStatementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSumInsured7(StorageStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode3(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkStatusCode4(StorageStatementDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkInsuredName3(StorageStatementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate4(StorageStatementDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName4(StorageStatementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPriority3(StorageStatementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkInsuredName5(StorageStatementDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
