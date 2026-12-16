/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCommissionValidator - generated from the policy administration domain model; maintained by hand since 2012-10-21.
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
 * Component that allocates broker commission once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2018-11-25
 */
@Component
public class BrokerCommissionValidator {

    public List<String> validate(BrokerCommissionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCommissionNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkPriority(dto, errors);
        checkCargoClass(dto, errors);
        checkRemarks(dto, errors);
        checkCreatedBy(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkCommissionNo(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCommissionNo();
        if (value == null || value.isBlank()) {
            errors.add("Commission no is required");
        } else if (value.length() > 12) {
            errors.add("Commission no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount(BrokerCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCountryCode(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfDischarge(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPriority(BrokerCommissionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkRemarks(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCreatedBy(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(BrokerCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount(BrokerCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkEffectiveDate(BrokerCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkDeductibleAmount(BrokerCommissionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs2(BrokerCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCargoClass2(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkRemarks2(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkUpdatedTs3(BrokerCommissionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate2(BrokerCommissionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCargoClass3(BrokerCommissionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
