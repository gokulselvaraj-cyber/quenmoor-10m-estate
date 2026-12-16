/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceClaimValidator - generated from the policy administration domain model; maintained by hand since 2001-05-25.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts reinsurance claim for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2020-03-10
 */
@Component
public class ReinsuranceClaimValidator {

    public List<String> validate(ReinsuranceClaimDto dto) {
        List<String> errors = new ArrayList<>();
        checkClaimNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkCargoClass(dto, errors);
        checkSettlementDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkClaimNo(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCargoClass(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSettlementDate(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTaxAmount(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceClaimDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossWeightKg(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossAmount2(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate3(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSettlementDate4(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1998, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkClaimNo2(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkClaimNo3(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate3(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossAmount3(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkExpiryDate4(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag2(ReinsuranceClaimDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate5(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass2(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkClaimNo4(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate5(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkSettlementDate6(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkClaimNo5(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossAmount4(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag3(ReinsuranceClaimDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReinsuranceRef4(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef5(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount5(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTaxAmount2(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSettlementDate7(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass4(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTaxAmount3(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkClaimNo6(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getClaimNo();
        if (value == null || value.isBlank()) {
            errors.add("Claim no is required");
        } else if (value.length() > 12) {
            errors.add("Claim no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSettlementDate8(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass5(ReinsuranceClaimDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTaxAmount4(ReinsuranceClaimDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkExpiryDate6(ReinsuranceClaimDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
