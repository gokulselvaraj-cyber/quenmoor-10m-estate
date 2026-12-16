/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandLimitValidator - generated from the policy administration domain model; maintained by hand since 1999-01-16.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts inland limit ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2007-04-28
 */
@Component
public class InlandLimitValidator {

    public List<String> validate(InlandLimitDto dto) {
        List<String> errors = new ArrayList<>();
        checkLimitNo(dto, errors);
        checkInlandRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkInsuredName(dto, errors);
        checkExpiryDate(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkApprovedFlag(dto, errors);
        checkTreatyRef(dto, errors);
        checkPriority(dto, errors);
        checkCreatedBy(dto, errors);
        checkStatusCode(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkLimitNo(InlandLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandLimitDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef(InlandLimitDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCurrencyCode(InlandLimitDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInsuredName(InlandLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkExpiryDate(InlandLimitDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPortOfDischarge(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag(InlandLimitDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTreatyRef(InlandLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPriority(InlandLimitDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedBy(InlandLimitDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkStatusCode(InlandLimitDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLimitNo2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedBy2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLimitNo3(InlandLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(InlandLimitDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkGrossWeightKg3(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg4(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkInsuredName2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPriority2(InlandLimitDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag2(InlandLimitDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag3(InlandLimitDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLimitNo4(InlandLimitDto dto, List<String> errors) {
        String value = dto.getLimitNo();
        if (value == null || value.isBlank()) {
            errors.add("Limit no is required");
        } else if (value.length() > 12) {
            errors.add("Limit no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge3(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag4(InlandLimitDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPortOfDischarge4(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTreatyRef2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge5(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge6(InlandLimitDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkInlandRef2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkPriority3(InlandLimitDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkExpiryDate3(InlandLimitDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkExpiryDate4(InlandLimitDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkStatusCode2(InlandLimitDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkTreatyRef3(InlandLimitDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(InlandLimitDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

}
