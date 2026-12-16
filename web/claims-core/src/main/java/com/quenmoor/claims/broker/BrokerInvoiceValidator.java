/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInvoiceValidator - generated from the policy administration domain model; maintained by hand since 2019-12-20.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles broker invoice for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2025-07-01
 */
@Component
public class BrokerInvoiceValidator {

    public List<String> validate(BrokerInvoiceDto dto) {
        List<String> errors = new ArrayList<>();
        checkInvoiceNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPriority(dto, errors);
        checkCurrencyCode(dto, errors);
        checkGrossAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLineCount(dto, errors);
        return errors;
    }

    private void checkInvoiceNo(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(BrokerInvoiceDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate(BrokerInvoiceDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPriority(BrokerInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCurrencyCode(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkGrossAmount(BrokerInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag(BrokerInvoiceDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkApprovedFlag(BrokerInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount(BrokerInvoiceDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLineCount2(BrokerInvoiceDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkUpdatedTs2(BrokerInvoiceDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode2(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCountryCode3(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPriority2(BrokerInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCountryCode4(BrokerInvoiceDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkApprovedFlag2(BrokerInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkUpdatedTs3(BrokerInvoiceDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate2(BrokerInvoiceDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

}
