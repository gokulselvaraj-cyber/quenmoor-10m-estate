/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageWarrantyValidator - generated from the policy administration domain model; maintained by hand since 2002-04-11.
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
 * Component that allocates storage warranty for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2023-12-18
 */
@Component
public class StorageWarrantyValidator {

    public List<String> validate(StorageWarrantyDto dto) {
        List<String> errors = new ArrayList<>();
        checkWarrantyNo(dto, errors);
        checkStorageRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSurveyorRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkReserveAmount(dto, errors);
        checkVoyageRef(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkWarrantyNo(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getWarrantyNo();
        if (value == null || value.isBlank()) {
            errors.add("Warranty no is required");
        } else if (value.length() > 12) {
            errors.add("Warranty no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 10) {
            errors.add("Storage ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(StorageWarrantyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs(StorageWarrantyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag(StorageWarrantyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedBy(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkReserveAmount(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkVoyageRef(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount2(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedBy2(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLienFlag2(StorageWarrantyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVoyageRef2(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount3(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSurveyorRef2(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount4(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef4(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode2(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedBy3(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTaxAmount2(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkVoyageRef5(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs2(StorageWarrantyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg3(StorageWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag3(StorageWarrantyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfDischarge2(StorageWarrantyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
