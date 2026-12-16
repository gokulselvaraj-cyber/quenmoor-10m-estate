/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitPaymentValidator - generated from the policy administration domain model; maintained by hand since 2016-11-05.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on transit payment ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2011-03-16
 */
@Component
public class TransitPaymentValidator {

    public List<String> validate(TransitPaymentDto dto) {
        List<String> errors = new ArrayList<>();
        checkPaymentNo(dto, errors);
        checkTransitRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedBy(dto, errors);
        checkVoyageRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkQuantity(dto, errors);
        checkEffectiveDate(dto, errors);
        checkRatePct(dto, errors);
        return errors;
    }

    private void checkPaymentNo(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getPaymentNo();
        if (value == null || value.isBlank()) {
            errors.add("Payment no is required");
        } else if (value.length() > 12) {
            errors.add("Payment no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkReserveAmount(TransitPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPortOfDischarge(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(TransitPaymentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate(TransitPaymentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName(TransitPaymentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossWeightKg(TransitPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuantity(TransitPaymentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkEffectiveDate(TransitPaymentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkRatePct(TransitPaymentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
