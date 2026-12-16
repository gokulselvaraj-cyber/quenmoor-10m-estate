/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRateValidator - generated from the policy administration domain model; maintained by hand since 2025-08-05.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates cargo rate for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 1996-06-26
 */
@Component
public class CargoRateValidator {

    public List<String> validate(CargoRateDto dto) {
        List<String> errors = new ArrayList<>();
        checkRateNo(dto, errors);
        checkCargoRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkSumInsured(dto, errors);
        checkCargoClass(dto, errors);
        checkTreatyRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkCountryCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkRateNo(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSumInsured(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCargoClass(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTreatyRef(CargoRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInsuredName(CargoRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCountryCode(CargoRateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossAmount(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkNetAmount(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCargoClass2(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoRef2(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs2(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRateNo2(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(CargoRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(CargoRateDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkRateNo3(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount2(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured2(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedTs3(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRateNo4(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkCargoRef3(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 16) {
            errors.add("Cargo ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs4(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSumInsured3(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTaxAmount2(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs5(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoClass3(CargoRateDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTaxAmount3(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkNetAmount2(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkNetAmount3(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRateNo5(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkNetAmount4(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTreatyRef3(CargoRateDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(CargoRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkRateNo6(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkRateNo7(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs6(CargoRateDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInsuredName3(CargoRateDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount3(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTaxAmount4(CargoRateDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRateNo8(CargoRateDto dto, List<String> errors) {
        String value = dto.getRateNo();
        if (value == null || value.isBlank()) {
            errors.add("Rate no is required");
        } else if (value.length() > 12) {
            errors.add("Rate no must not exceed 12 characters");
        }
    }

}
