/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVoyageValidator - generated from the policy administration domain model; maintained by hand since 2016-09-04.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance voyage ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1994-04-24
 */
@Component
public class ReinsuranceVoyageValidator {

    public List<String> validate(ReinsuranceVoyageDto dto) {
        List<String> errors = new ArrayList<>();
        checkVoyageNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkPortOfLoading(dto, errors);
        checkExpiryDate(dto, errors);
        checkCargoClass(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkContainerCount(dto, errors);
        checkLineCount(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkVoyageRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        return errors;
    }

    private void checkVoyageNo(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(ReinsuranceVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfLoading(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag(ReinsuranceVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContainerCount(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageRef(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkDeductibleAmount2(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkExpiryDate2(ReinsuranceVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossAmount2(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount3(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageNo2(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount4(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag2(ReinsuranceVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVoyageNo3(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkContainerCount2(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkDeductibleAmount3(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading2(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount3(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossAmount5(ReinsuranceVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkExpiryDate3(ReinsuranceVoyageDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount2(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContainerCount4(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef2(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkVoyageRef3(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge3(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageNo4(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge4(ReinsuranceVoyageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs2(ReinsuranceVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContainerCount5(ReinsuranceVoyageDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
