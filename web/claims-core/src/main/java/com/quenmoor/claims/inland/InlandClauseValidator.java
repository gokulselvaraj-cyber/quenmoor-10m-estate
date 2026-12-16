/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandClauseValidator - generated from the policy administration domain model; maintained by hand since 2017-02-28.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts inland clause ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2009-01-19
 */
@Component
public class InlandClauseValidator {

    public List<String> validate(InlandClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkInlandRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCancelledFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVoyageRef(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkClauseNo(InlandClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandClauseDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkApprovedFlag(InlandClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCancelledFlag(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTaxAmount(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkEffectiveDate(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPortOfDischarge(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageRef(InlandClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfDischarge2(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag2(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge3(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTaxAmount2(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkApprovedFlag2(InlandClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs2(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate2(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTaxAmount3(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCancelledFlag3(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkExpiryDate3(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate2(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVoyageRef2(InlandClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount4(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInlandRef2(InlandClauseDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag4(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVoyageRef3(InlandClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkClauseNo2(InlandClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs3(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInlandRef3(InlandClauseDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef4(InlandClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount5(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInlandRef4(InlandClauseDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag5(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag6(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkApprovedFlag3(InlandClauseDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkClauseNo3(InlandClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkClauseNo4(InlandClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkInlandRef5(InlandClauseDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 16) {
            errors.add("Inland ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag7(InlandClauseDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkEffectiveDate3(InlandClauseDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs4(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfDischarge4(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTaxAmount6(InlandClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs5(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfDischarge5(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkUpdatedTs6(InlandClauseDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef5(InlandClauseDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge6(InlandClauseDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
