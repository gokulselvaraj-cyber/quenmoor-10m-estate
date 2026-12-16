/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoContainerValidator - generated from the policy administration domain model; maintained by hand since 2021-08-10.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives cargo container when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2005-05-24
 */
@Component
public class CargoContainerValidator {

    public List<String> validate(CargoContainerDto dto) {
        List<String> errors = new ArrayList<>();
        checkContainerNo(dto, errors);
        checkCargoRef(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkTaxAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkReserveAmount(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkContainerNo(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkLineCount(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag(CargoContainerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTaxAmount(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossAmount(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContactEmail(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveAmount(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSettlementDate(CargoContainerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkContactEmail2(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCargoRef2(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkLineCount2(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkGrossAmount2(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs2(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoRef3(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkCargoRef4(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs3(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount2(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTaxAmount2(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs4(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail3(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCargoRef5(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs5(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount3(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount4(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount5(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCargoRef6(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkGrossAmount3(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTaxAmount3(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCargoRef7(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkContainerNo2(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkCargoRef8(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkContainerNo3(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs6(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount3(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContactEmail4(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCreatedTs7(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs8(CargoContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag2(CargoContainerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoRef9(CargoContainerDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag3(CargoContainerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount4(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSettlementDate2(CargoContainerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkLineCount6(CargoContainerDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContainerNo4(CargoContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount4(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount5(CargoContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

}
