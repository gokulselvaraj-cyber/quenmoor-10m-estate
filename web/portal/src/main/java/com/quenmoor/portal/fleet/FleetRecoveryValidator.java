/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetRecoveryValidator - generated from the policy administration domain model; maintained by hand since 2004-01-11.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives fleet recovery for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2014-11-18
 */
@Component
public class FleetRecoveryValidator {

    public List<String> validate(FleetRecoveryDto dto) {
        List<String> errors = new ArrayList<>();
        checkRecoveryNo(dto, errors);
        checkFleetRef(dto, errors);
        checkLineCount(dto, errors);
        checkCreatedTs(dto, errors);
        checkRatePct(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkSettlementDate(dto, errors);
        checkInsuredName(dto, errors);
        checkQuantity(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkRecoveryNo(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 12) {
            errors.add("Fleet ref must not exceed 12 characters");
        }
    }

    private void checkLineCount(FleetRecoveryDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCreatedTs(FleetRecoveryDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkRatePct(FleetRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedBy(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(FleetRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkInsuredName(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity(FleetRecoveryDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCountryCode(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedBy2(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkQuantity2(FleetRecoveryDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs2(FleetRecoveryDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate2(FleetRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkRecoveryNo2(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCountryCode2(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkInsuredName2(FleetRecoveryDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

}
