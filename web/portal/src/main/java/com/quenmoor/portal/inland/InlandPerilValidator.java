/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandPerilValidator - generated from the policy administration domain model; maintained by hand since 2017-12-18.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts inland peril before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2025-08-25
 */
@Component
public class InlandPerilValidator {

    public List<String> validate(InlandPerilDto dto) {
        List<String> errors = new ArrayList<>();
        checkPerilNo(dto, errors);
        checkInlandRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkContainerCount(dto, errors);
        checkVesselName(dto, errors);
        checkCargoClass(dto, errors);
        checkQuantity(dto, errors);
        checkSurveyorRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkPerilNo(InlandPerilDto dto, List<String> errors) {
        String value = dto.getPerilNo();
        if (value == null || value.isBlank()) {
            errors.add("Peril no is required");
        } else if (value.length() > 12) {
            errors.add("Peril no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandPerilDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(InlandPerilDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkContainerCount(InlandPerilDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName(InlandPerilDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCargoClass(InlandPerilDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkQuantity(InlandPerilDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSurveyorRef(InlandPerilDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(InlandPerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount(InlandPerilDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate2(InlandPerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(InlandPerilDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef2(InlandPerilDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef3(InlandPerilDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
