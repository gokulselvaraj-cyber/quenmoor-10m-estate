/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2020-01-09.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives broker deductible once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2005-11-04
 */
@Component
public class BrokerDeductibleValidator {

    public List<String> validate(BrokerDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCurrencyCode(dto, errors);
        checkTreatyRef(dto, errors);
        checkLineCount(dto, errors);
        checkContactEmail(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate(BrokerDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCancelledFlag(BrokerDeductibleDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCurrencyCode(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkTreatyRef(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(BrokerDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContactEmail(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTaxAmount(BrokerDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCurrencyCode2(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContactEmail2(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCurrencyCode3(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount2(BrokerDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef2(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkLineCount2(BrokerDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount3(BrokerDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTaxAmount3(BrokerDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleNo2(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode4(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef3(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate2(BrokerDeductibleDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTreatyRef3(BrokerDeductibleDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount4(BrokerDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
