/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerIncidentValidator - generated from the policy administration domain model; maintained by hand since 2022-09-23.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts broker incident when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2018-11-11
 */
@Component
public class BrokerIncidentValidator {

    public List<String> validate(BrokerIncidentDto dto) {
        List<String> errors = new ArrayList<>();
        checkIncidentNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkExpiryDate(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkStatusCode(dto, errors);
        checkSettlementDate(dto, errors);
        checkTaxAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkIncidentNo(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkCreatedTs(BrokerIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkExpiryDate(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkEffectiveDate(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCurrencyCode(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkStatusCode(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSettlementDate(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkTaxAmount(BrokerIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount(BrokerIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCountryCode(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTaxAmount2(BrokerIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkEffectiveDate2(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkEffectiveDate3(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkExpiryDate2(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkStatusCode2(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs2(BrokerIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkEffectiveDate4(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2007, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkBrokerRef2(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkIncidentNo2(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs3(BrokerIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount2(BrokerIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkSettlementDate2(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkDeductibleAmount3(BrokerIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkStatusCode3(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef3(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef4(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef5(BrokerIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkSettlementDate3(BrokerIncidentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
