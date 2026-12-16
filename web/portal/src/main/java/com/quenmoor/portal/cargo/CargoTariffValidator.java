/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoTariffValidator - generated from the policy administration domain model; maintained by hand since 2014-06-23.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses cargo tariff for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-12-28
 */
@Component
public class CargoTariffValidator {

    public List<String> validate(CargoTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkCargoRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkReserveAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkLineCount(dto, errors);
        checkSettlementDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkExpiryDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkCurrencyCode(dto, errors);
        return errors;
    }

    private void checkTariffNo(CargoTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(CargoTariffDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkReserveAmount(CargoTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCargoClass(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLineCount(CargoTariffDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate(CargoTariffDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTaxAmount(CargoTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossWeightKg(CargoTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkExpiryDate(CargoTariffDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVoyageRef(CargoTariffDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCurrencyCode(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount2(CargoTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTariffNo2(CargoTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount3(CargoTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkExpiryDate2(CargoTariffDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass2(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass3(CargoTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
