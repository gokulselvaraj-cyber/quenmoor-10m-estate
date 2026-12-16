/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandAllocationValidator - generated from the policy administration domain model; maintained by hand since 2016-06-12.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates inland allocation before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2012-06-08
 */
@Component
public class InlandAllocationValidator {

    public List<String> validate(InlandAllocationDto dto) {
        List<String> errors = new ArrayList<>();
        checkAllocationNo(dto, errors);
        checkInlandRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCancelledFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPortOfLoading(dto, errors);
        return errors;
    }

    private void checkAllocationNo(InlandAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandAllocationDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(InlandAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkLienFlag(InlandAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossWeightKg(InlandAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCancelledFlag(InlandAllocationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkNetAmount(InlandAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContainerCount(InlandAllocationDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag(InlandAllocationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkEffectiveDate(InlandAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPortOfLoading(InlandAllocationDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLienFlag2(InlandAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate2(InlandAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag2(InlandAllocationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkNetAmount2(InlandAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkInlandRef2(InlandAllocationDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(InlandAllocationDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLienFlag3(InlandAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossWeightKg2(InlandAllocationDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag4(InlandAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag3(InlandAllocationDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkAllocationNo2(InlandAllocationDto dto, List<String> errors) {
        String value = dto.getAllocationNo();
        if (value == null || value.isBlank()) {
            errors.add("Allocation no is required");
        } else if (value.length() > 12) {
            errors.add("Allocation no must not exceed 12 characters");
        }
    }

    private void checkLienFlag5(InlandAllocationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
