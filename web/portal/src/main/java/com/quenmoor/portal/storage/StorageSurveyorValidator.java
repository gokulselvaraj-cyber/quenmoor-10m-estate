/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSurveyorValidator - generated from the policy administration domain model; maintained by hand since 2006-12-08.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates storage surveyor for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2024-08-26
 */
@Component
public class StorageSurveyorValidator {

    public List<String> validate(StorageSurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkStorageRef(dto, errors);
        checkNetAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkNetAmount(StorageSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkApprovedFlag(StorageSurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount(StorageSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount(StorageSurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedTs(StorageSurveyorDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount(StorageSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs(StorageSurveyorDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkStorageRef2(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkSurveyorNo2(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkReserveAmount2(StorageSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount2(StorageSurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContainerCount3(StorageSurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSurveyorNo3(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkSurveyorNo4(StorageSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

}
