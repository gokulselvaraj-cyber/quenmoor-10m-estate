/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineExclusionValidator - generated from the policy administration domain model; maintained by hand since 2022-09-24.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches marine exclusion once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-07-10
 */
@Component
public class MarineExclusionValidator {

    public List<String> validate(MarineExclusionDto dto) {
        List<String> errors = new ArrayList<>();
        checkExclusionNo(dto, errors);
        checkMarineRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkLienFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCreatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        return errors;
    }

    private void checkExclusionNo(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getExclusionNo();
        if (value == null || value.isBlank()) {
            errors.add("Exclusion no is required");
        } else if (value.length() > 12) {
            errors.add("Exclusion no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossAmount(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSurveyorRef(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLienFlag(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate(MarineExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedTs(MarineExclusionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVesselName(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkEffectiveDate2(MarineExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLienFlag2(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName2(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVesselName3(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedBy2(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkEffectiveDate3(MarineExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSumInsured2(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef2(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag3(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDeductibleAmount2(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSurveyorRef3(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(MarineExclusionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg3(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSurveyorRef4(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate4(MarineExclusionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkMarineRef2(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag4(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount2(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkMarineRef3(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag5(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode2(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs3(MarineExclusionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag6(MarineExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode3(MarineExclusionDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs4(MarineExclusionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg4(MarineExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
