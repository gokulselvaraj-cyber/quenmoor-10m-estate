/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageInspectionValidator - generated from the policy administration domain model; maintained by hand since 2007-09-09.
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
 * Component that enriches storage inspection once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2020-05-27
 */
@Component
public class StorageInspectionValidator {

    public List<String> validate(StorageInspectionDto dto) {
        List<String> errors = new ArrayList<>();
        checkInspectionNo(dto, errors);
        checkStorageRef(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        checkRemarks(dto, errors);
        checkEffectiveDate(dto, errors);
        checkGrossAmount(dto, errors);
        checkTaxAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkReserveAmount(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkInspectionNo(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkVesselName(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkEffectiveDate(StorageInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTaxAmount(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCargoClass(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkReserveAmount(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCreatedTs(StorageInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoClass2(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkStorageRef2(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured2(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRemarks2(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkStorageRef3(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount2(StorageInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCargoClass3(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInspectionNo2(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkRemarks3(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkInspectionNo3(StorageInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

}
