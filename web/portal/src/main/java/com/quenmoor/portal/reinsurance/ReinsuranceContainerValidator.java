/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceContainerValidator - generated from the policy administration domain model; maintained by hand since 2024-10-27.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates reinsurance container when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1996-04-05
 */
@Component
public class ReinsuranceContainerValidator {

    public List<String> validate(ReinsuranceContainerDto dto) {
        List<String> errors = new ArrayList<>();
        checkContainerNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkGrossAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedBy(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkContainerNo(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkEffectiveDate(ReinsuranceContainerDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkGrossAmount(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs(ReinsuranceContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPerilCode(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCargoClass(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSettlementDate(ReinsuranceContainerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossAmount2(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs2(ReinsuranceContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossAmount3(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedBy2(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedTs3(ReinsuranceContainerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedBy3(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPerilCode2(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkReserveAmount2(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSettlementDate2(ReinsuranceContainerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount3(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount4(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkGrossAmount4(ReinsuranceContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode3(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkContainerNo2(ReinsuranceContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

}
