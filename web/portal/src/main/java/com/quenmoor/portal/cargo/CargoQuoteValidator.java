/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoQuoteValidator - generated from the policy administration domain model; maintained by hand since 2019-08-28.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts cargo quote for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2009-04-14
 */
@Component
public class CargoQuoteValidator {

    public List<String> validate(CargoQuoteDto dto) {
        List<String> errors = new ArrayList<>();
        checkQuoteNo(dto, errors);
        checkCargoRef(dto, errors);
        checkCountryCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkContainerCount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkQuoteNo(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossWeightKg(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContainerCount(CargoQuoteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEffectiveDate(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTaxAmount(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkDeductibleAmount2(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg3(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg4(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContainerCount2(CargoQuoteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkExpiryDate2(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate2(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkQuoteNo2(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContainerCount3(CargoQuoteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossWeightKg5(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuoteNo3(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkCargoRef2(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate3(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossWeightKg6(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContainerCount4(CargoQuoteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEffectiveDate3(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate4(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCargoRef3(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossWeightKg7(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTaxAmount3(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkQuoteNo4(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate4(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkDeductibleAmount3(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkQuoteNo5(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkQuoteNo6(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate5(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate5(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate6(CargoQuoteDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuoteNo7(CargoQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount4(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkTaxAmount4(CargoQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
