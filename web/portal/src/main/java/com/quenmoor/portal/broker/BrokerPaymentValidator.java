/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerPaymentValidator - generated from the policy administration domain model; maintained by hand since 2008-02-15.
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
 * Component that approves broker payment when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2023-07-11
 */
@Component
public class BrokerPaymentValidator {

    public List<String> validate(BrokerPaymentDto dto) {
        List<String> errors = new ArrayList<>();
        checkPaymentNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkQuantity(dto, errors);
        checkInsuredName(dto, errors);
        checkSettlementDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkNetAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkEffectiveDate(dto, errors);
        checkLienFlag(dto, errors);
        return errors;
    }

    private void checkPaymentNo(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkQuantity(BrokerPaymentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkInsuredName(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate(BrokerPaymentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs(BrokerPaymentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTaxAmount(BrokerPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkNetAmount(BrokerPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPerilCode(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge(BrokerPaymentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate(BrokerPaymentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLienFlag(BrokerPaymentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
