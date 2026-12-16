/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityClauseValidator - generated from the policy administration domain model; maintained by hand since 2010-05-15.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on liability clause for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2006-12-24
 */
@Component
public class LiabilityClauseValidator {

    public List<String> validate(LiabilityClauseDto dto) {
        List<String> errors = new ArrayList<>();
        checkClauseNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkSumInsured(dto, errors);
        checkTreatyRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkInsuredName(dto, errors);
        checkStatusCode(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkClauseNo(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 16) {
            errors.add("Liability ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTreatyRef(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCurrencyCode(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInsuredName(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkStatusCode(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkRatePct(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkClauseNo2(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getClauseNo();
        if (value == null || value.isBlank()) {
            errors.add("Clause no is required");
        } else if (value.length() > 12) {
            errors.add("Clause no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkRatePct2(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkReserveAmount2(LiabilityClauseDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkInsuredName2(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCurrencyCode2(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInsuredName3(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTreatyRef2(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode3(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode4(LiabilityClauseDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

}
