/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineJournalValidator - generated from the policy administration domain model; maintained by hand since 2013-11-11.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates marine journal once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2017-01-20
 */
@Component
public class MarineJournalValidator {

    public List<String> validate(MarineJournalDto dto) {
        List<String> errors = new ArrayList<>();
        checkJournalNo(dto, errors);
        checkMarineRef(dto, errors);
        checkCountryCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkTaxAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkStatusCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkJournalNo(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineJournalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs(MarineJournalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCurrencyCode(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStatusCode(MarineJournalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag(MarineJournalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkGrossWeightKg(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg2(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkStatusCode2(MarineJournalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCountryCode2(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkMarineRef2(MarineJournalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode3(MarineJournalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount2(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs2(MarineJournalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount3(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkMarineRef3(MarineJournalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag2(MarineJournalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkJournalNo2(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg3(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCountryCode3(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTaxAmount4(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount5(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkStatusCode4(MarineJournalDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode2(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkJournalNo3(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkCountryCode4(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs3(MarineJournalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount6(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCurrencyCode3(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkJournalNo4(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg4(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCountryCode5(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkJournalNo5(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode4(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCountryCode6(MarineJournalDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkApprovedFlag3(MarineJournalDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkJournalNo6(MarineJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount7(MarineJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
