/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCessionValidator - generated from the policy administration domain model; maintained by hand since 2000-06-27.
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
 * Component that loads storage cession before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2024-02-05
 */
@Component
public class StorageCessionValidator {

    public List<String> validate(StorageCessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCessionNo(dto, errors);
        checkStorageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkStatusCode(dto, errors);
        checkNetAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkCessionNo(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(StorageCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCurrencyCode(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStatusCode(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkNetAmount(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate(StorageCessionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs2(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs3(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs4(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStorageRef2(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkCessionNo2(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg2(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg3(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkNetAmount2(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate2(StorageCessionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount3(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkReserveAmount2(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkStatusCode2(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCessionNo3(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkNetAmount4(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate3(StorageCessionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkStorageRef3(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs5(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCurrencyCode3(StorageCessionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStorageRef4(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate4(StorageCessionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag2(StorageCessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkStatusCode3(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkStorageRef5(StorageCessionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 12) {
            errors.add("Storage ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs6(StorageCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg4(StorageCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
