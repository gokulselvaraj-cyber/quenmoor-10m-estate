/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceJournalValidator - generated from the policy administration domain model; maintained by hand since 2012-06-07.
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
 * Component that re-rates reinsurance journal when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2016-09-18
 */
@Component
public class ReinsuranceJournalValidator {

    public List<String> validate(ReinsuranceJournalDto dto) {
        List<String> errors = new ArrayList<>();
        checkJournalNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkContainerCount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkInsuredName(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkJournalNo(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceJournalDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkDeductibleAmount(ReinsuranceJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossAmount(ReinsuranceJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount(ReinsuranceJournalDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEffectiveDate(ReinsuranceJournalDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInsuredName(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkNetAmount(ReinsuranceJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkInsuredName2(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTreatyRef2(ReinsuranceJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(ReinsuranceJournalDto dto, List<String> errors) {
        // updated ts needs no validation
    }

}
