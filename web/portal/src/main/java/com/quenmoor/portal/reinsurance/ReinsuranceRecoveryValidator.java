/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRecoveryValidator - generated from the policy administration domain model; maintained by hand since 2018-06-21.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance recovery so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1995-07-08
 */
@Component
public class ReinsuranceRecoveryValidator {

    public List<String> validate(ReinsuranceRecoveryDto dto) {
        List<String> errors = new ArrayList<>();
        checkRecoveryNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkExpiryDate(dto, errors);
        checkPriority(dto, errors);
        checkLineCount(dto, errors);
        checkLienFlag(dto, errors);
        checkRemarks(dto, errors);
        checkVesselName(dto, errors);
        checkInsuredName(dto, errors);
        return errors;
    }

    private void checkRecoveryNo(ReinsuranceRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceRecoveryDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkExpiryDate(ReinsuranceRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPriority(ReinsuranceRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount(ReinsuranceRecoveryDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkRemarks(ReinsuranceRecoveryDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkVesselName(ReinsuranceRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName(ReinsuranceRecoveryDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate2(ReinsuranceRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

}
