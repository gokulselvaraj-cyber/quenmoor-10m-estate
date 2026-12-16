/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreCurrencyValidator - generated from the policy administration domain model; maintained by hand since 2018-04-04.
 */
package com.quenmoor.claims.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens offshore currency once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2025-04-22
 */
@Component
public class OffshoreCurrencyValidator {

    public List<String> validate(OffshoreCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkCountryCode(dto, errors);
        checkLineCount(dto, errors);
        checkBrokerRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkGrossAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkQuantity(dto, errors);
        checkCreatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkLineCount(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVoyageRef(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossAmount(OffshoreCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkApprovedFlag(OffshoreCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs(OffshoreCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate(OffshoreCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSettlementDate(OffshoreCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCountryCode2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkEffectiveDate2(OffshoreCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkOffshoreRef2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkOffshoreRef3(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 16) {
            errors.add("Offshore ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode3(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedTs2(OffshoreCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount2(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount4(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVoyageRef2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount2(OffshoreCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLineCount5(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSettlementDate2(OffshoreCurrencyDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTreatyRef3(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs3(OffshoreCurrencyDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount6(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount7(OffshoreCurrencyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkApprovedFlag2(OffshoreCurrencyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCurrencyNo2(OffshoreCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

}
