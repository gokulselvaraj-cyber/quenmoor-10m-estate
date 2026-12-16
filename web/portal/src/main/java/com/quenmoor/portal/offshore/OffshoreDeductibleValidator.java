/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2016-08-11.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives offshore deductible when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1997-01-05
 */
@Component
public class OffshoreDeductibleValidator {

    public List<String> validate(OffshoreDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkSumInsured(dto, errors);
        checkSettlementDate(dto, errors);
        checkGrossAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLineCount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkCargoClass(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(OffshoreDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreDeductibleDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(OffshoreDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSettlementDate(OffshoreDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossAmount(OffshoreDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCancelledFlag(OffshoreDeductibleDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLineCount(OffshoreDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSurveyorRef(OffshoreDeductibleDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount(OffshoreDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount(OffshoreDeductibleDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCargoClass(OffshoreDeductibleDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkEffectiveDate(OffshoreDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode(OffshoreDeductibleDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
