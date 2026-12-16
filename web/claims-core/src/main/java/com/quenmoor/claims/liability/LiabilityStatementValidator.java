/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityStatementValidator - generated from the policy administration domain model; maintained by hand since 1996-08-07.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves liability statement for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2021-12-10
 */
@Component
public class LiabilityStatementValidator {

    public List<String> validate(LiabilityStatementDto dto) {
        List<String> errors = new ArrayList<>();
        checkStatementNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkRatePct(dto, errors);
        checkSumInsured(dto, errors);
        checkGrossAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkContactEmail(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkStatementNo(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkEffectiveDate(LiabilityStatementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossAmount(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCurrencyCode(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(LiabilityStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTreatyRef(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRatePct2(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkStatementNo2(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef2(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkContactEmail3(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRatePct3(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs2(LiabilityStatementDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate2(LiabilityStatementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLiabilityRef3(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkRatePct4(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkEffectiveDate3(LiabilityStatementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLiabilityRef4(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkEffectiveDate4(LiabilityStatementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct5(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkGrossAmount2(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContactEmail4(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkGrossAmount3(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkTreatyRef2(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount4(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkRatePct6(LiabilityStatementDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTreatyRef3(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatementNo3(LiabilityStatementDto dto, List<String> errors) {
        String value = dto.getStatementNo();
        if (value == null || value.isBlank()) {
            errors.add("Statement no is required");
        } else if (value.length() > 12) {
            errors.add("Statement no must not exceed 12 characters");
        }
    }

}
