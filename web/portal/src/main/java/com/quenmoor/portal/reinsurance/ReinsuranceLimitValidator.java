/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceLimitValidator - generated from the policy administration domain model; maintained by hand since 2009-11-03.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on reinsurance limit when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2014-04-21
 */
@Component
public class ReinsuranceLimitValidator {

    public List<String> validate(ReinsuranceLimitDto dto) {
        List<String> errors = new ArrayList<>();
        checkLimitNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedBy(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkLimitNo(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(ReinsuranceLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkInsuredName(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkEffectiveDate(ReinsuranceLimitDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilCode(ReinsuranceLimitDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
