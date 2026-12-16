/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullInvoiceValidator - generated from the policy administration domain model; maintained by hand since 2006-06-21.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates hull invoice for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2009-08-28
 */
@Component
public class HullInvoiceValidator {

    public List<String> validate(HullInvoiceDto dto) {
        List<String> errors = new ArrayList<>();
        checkInvoiceNo(dto, errors);
        checkHullRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkExpiryDate(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCurrencyCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkInvoiceNo(HullInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullInvoiceDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 10) {
            errors.add("Hull ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag(HullInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkNetAmount(HullInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPortOfDischarge(HullInvoiceDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkExpiryDate(HullInvoiceDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossWeightKg(HullInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCurrencyCode(HullInvoiceDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkTaxAmount(HullInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs(HullInvoiceDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfDischarge2(HullInvoiceDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
