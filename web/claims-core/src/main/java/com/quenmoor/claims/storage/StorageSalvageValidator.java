/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageSalvageValidator - generated from the policy administration domain model; maintained by hand since 2006-06-06.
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
 * Component that re-rates storage salvage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2006-09-20
 */
@Component
public class StorageSalvageValidator {

    public List<String> validate(StorageSalvageDto dto) {
        List<String> errors = new ArrayList<>();
        checkSalvageNo(dto, errors);
        checkStorageRef(dto, errors);
        checkCargoClass(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkSurveyorRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkContactEmail(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkSalvageNo(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount(StorageSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCurrencyCode(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(StorageSalvageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContactEmail(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkEffectiveDate(StorageSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkStorageRef2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkSalvageNo2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkStorageRef3(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkEffectiveDate2(StorageSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCargoClass2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkUpdatedTs2(StorageSalvageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkStorageRef4(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkStorageRef5(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount2(StorageSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass3(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContactEmail2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkEffectiveDate3(StorageSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode2(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkDeductibleAmount3(StorageSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContactEmail3(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStorageRef6(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount4(StorageSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContactEmail4(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSalvageNo3(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate4(StorageSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSalvageNo4(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkCargoClass4(StorageSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
