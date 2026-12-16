/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitRateValidator - generated from the policy administration domain model; maintained by hand since 2025-05-05.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit rate for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-06-21
 */
@Component
public class TransitRateValidator {

    public List<String> validate(TransitRateDto dto) {
        List<String> errors = new ArrayList<>();
        checkRateNo(dto, errors);
        checkTransitRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkReserveAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkSettlementDate(dto, errors);
        checkCountryCode(dto, errors);
        checkLineCount(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkRateNo(TransitRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitRateDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkReserveAmount(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSettlementDate(TransitRateDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCountryCode(TransitRateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLineCount(TransitRateDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkEffectiveDate(TransitRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate2(TransitRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkReserveAmount2(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkRateNo2(TransitRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkTransitRef2(TransitRateDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkTransitRef3(TransitRateDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount3(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTaxAmount2(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTransitRef4(TransitRateDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate3(TransitRateDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTransitRef5(TransitRateDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount3(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSumInsured2(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSumInsured3(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLineCount2(TransitRateDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkReserveAmount4(TransitRateDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
