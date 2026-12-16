/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSalvageValidator - generated from the policy administration domain model; maintained by hand since 2024-03-25.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts inland salvage before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2018-02-10
 */
@Component
public class InlandSalvageValidator {

    public List<String> validate(InlandSalvageDto dto) {
        List<String> errors = new ArrayList<>();
        checkSalvageNo(dto, errors);
        checkInlandRef(dto, errors);
        checkStatusCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkInsuredName(dto, errors);
        checkApprovedFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkLineCount(dto, errors);
        checkSettlementDate(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkSalvageNo(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkInsuredName(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag(InlandSalvageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkGrossAmount(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(InlandSalvageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate(InlandSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCancelledFlag(InlandSalvageDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoClass(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTaxAmount(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInsuredName2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount2(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInlandRef2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName3(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTreatyRef2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg2(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSalvageNo2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkInsuredName4(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossWeightKg3(InlandSalvageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSettlementDate2(InlandSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkApprovedFlag2(InlandSalvageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate3(InlandSalvageDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass2(InlandSalvageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
