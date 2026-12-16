/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoClaimValidator - generated from the policy administration domain model; maintained by hand since 2013-09-08.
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
 * Component that reports on cargo claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2011-06-03
 */
@Component
public class CargoClaimValidator {

    public List<String> validate(CargoClaimDto dto) {
        List<String> errors = new ArrayList<>();
        checkClaimNo(dto, errors);
        checkCargoRef(dto, errors);
        checkQuantity(dto, errors);
        checkContainerCount(dto, errors);
        checkBrokerRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPerilCode(dto, errors);
        checkPriority(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkContactEmail(dto, errors);
        checkCreatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkClaimNo(CargoClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoClaimDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkQuantity(CargoClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContainerCount(CargoClaimDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkBrokerRef(CargoClaimDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkEffectiveDate(CargoClaimDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilCode(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPriority(CargoClaimDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfDischarge(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(CargoClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContactEmail(CargoClaimDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCreatedTs(CargoClaimDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount(CargoClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTaxAmount2(CargoClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPerilCode2(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContactEmail2(CargoClaimDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPortOfDischarge3(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge4(CargoClaimDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate2(CargoClaimDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossWeightKg2(CargoClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkEffectiveDate3(CargoClaimDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkQuantity2(CargoClaimDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount3(CargoClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkBrokerRef2(CargoClaimDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
