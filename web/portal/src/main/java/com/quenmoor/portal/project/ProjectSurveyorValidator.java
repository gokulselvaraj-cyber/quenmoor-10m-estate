/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectSurveyorValidator - generated from the policy administration domain model; maintained by hand since 1999-05-28.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches project surveyor when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2014-03-09
 */
@Component
public class ProjectSurveyorValidator {

    public List<String> validate(ProjectSurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkProjectRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkExpiryDate(dto, errors);
        checkInsuredName(dto, errors);
        checkQuantity(dto, errors);
        checkCreatedBy(dto, errors);
        checkUpdatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkLienFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkInsuredName(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedBy(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(ProjectSurveyorDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLienFlag(ProjectSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity2(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkUpdatedTs2(ProjectSurveyorDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate2(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkDeductibleAmount2(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkInsuredName2(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkReserveAmount2(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkProjectRef2(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate2(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorNo2(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkQuantity3(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkExpiryDate3(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag2(ProjectSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity4(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLienFlag3(ProjectSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity5(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkUpdatedTs3(ProjectSurveyorDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSurveyorNo3(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkSurveyorNo4(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkQuantity6(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSurveyorNo5(ProjectSurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount3(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount4(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuantity7(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity8(ProjectSurveyorDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDeductibleAmount5(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag4(ProjectSurveyorDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount3(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkEffectiveDate3(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkReserveAmount4(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkEffectiveDate4(ProjectSurveyorDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkDeductibleAmount6(ProjectSurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

}
