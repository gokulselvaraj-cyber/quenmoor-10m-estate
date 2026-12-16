/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageCurrencyValidator - generated from the policy administration domain model; maintained by hand since 2002-05-02.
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
 * Component that reports on storage currency ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2022-08-08
 */
@Component
public class StorageCurrencyValidator {

    public List<String> validate(StorageCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkStorageRef(dto, errors);
        checkPriority(dto, errors);
        checkStatusCode(dto, errors);
        checkContactEmail(dto, errors);
        checkCreatedTs(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkContainerCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkPriority(StorageCurrencyDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkContactEmail(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCreatedTs(StorageCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSurveyorRef(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(StorageCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContainerCount(StorageCurrencyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(StorageCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkStorageRef2(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode2(StorageCurrencyDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag2(StorageCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

}
