/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullCurrencyValidator - generated from the policy administration domain model; maintained by hand since 2013-07-01.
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
 * Component that posts hull currency so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2008-08-02
 */
@Component
public class HullCurrencyValidator {

    public List<String> validate(HullCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkHullRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkQuantity(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedTs(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount(HullCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkEffectiveDate(HullCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVoyageRef(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkExpiryDate(HullCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity(HullCurrencyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossWeightKg(HullCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVesselName(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs(HullCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCargoClass(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass2(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkHullRef2(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkCreatedBy2(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedBy3(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkEffectiveDate2(HullCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg2(HullCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVoyageRef3(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef4(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyNo2(HullCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(HullCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

}
