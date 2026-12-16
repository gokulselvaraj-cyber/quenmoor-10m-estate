/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInspectionValidator - generated from the policy administration domain model; maintained by hand since 2010-07-26.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches hull inspection for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2014-09-06
 */
@Component
public class HullInspectionValidator {

    public List<String> validate(HullInspectionDto dto) {
        List<String> errors = new ArrayList<>();
        checkInspectionNo(dto, errors);
        checkHullRef(dto, errors);
        checkPriority(dto, errors);
        checkCreatedTs(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkEffectiveDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkRemarks(dto, errors);
        checkStatusCode(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkInspectionNo(HullInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullInspectionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkPriority(HullInspectionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedTs(HullInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkApprovedFlag(HullInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkEffectiveDate(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTaxAmount(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks(HullInspectionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkStatusCode(HullInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs(HullInspectionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag2(HullInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority2(HullInspectionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPriority3(HullInspectionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkHullRef2(HullInspectionDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkEffectiveDate2(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInspectionNo2(HullInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag3(HullInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs2(HullInspectionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInspectionNo3(HullInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkInspectionNo4(HullInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag4(HullInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount2(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkEffectiveDate4(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg3(HullInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkEffectiveDate5(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate6(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate7(HullInspectionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedTs2(HullInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInspectionNo5(HullInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(HullInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag5(HullInspectionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks2(HullInspectionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedTs3(HullInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkStatusCode3(HullInspectionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

}
