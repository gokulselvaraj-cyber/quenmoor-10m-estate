/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullVoyageValidator - generated from the policy administration domain model; maintained by hand since 2012-08-24.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives hull voyage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2013-12-15
 */
@Component
public class HullVoyageValidator {

    public List<String> validate(HullVoyageDto dto) {
        List<String> errors = new ArrayList<>();
        checkVoyageNo(dto, errors);
        checkHullRef(dto, errors);
        checkSumInsured(dto, errors);
        checkUpdatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkNetAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkVoyageNo(HullVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullVoyageDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(HullVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkUpdatedTs(HullVoyageDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate(HullVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate(HullVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkNetAmount(HullVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSurveyorRef(HullVoyageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(HullVoyageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossWeightKg(HullVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContactEmail(HullVoyageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContactEmail2(HullVoyageDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkHullRef2(HullVoyageDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkHullRef3(HullVoyageDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate2(HullVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSurveyorRef2(HullVoyageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(HullVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
