/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRecoveryValidator - generated from the policy administration domain model; maintained by hand since 2013-08-22.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on marine recovery once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 1997-03-07
 */
@Component
public class MarineRecoveryValidator {

    public List<String> validate(MarineRecoveryDto dto) {
        List<String> errors = new ArrayList<>();
        checkRecoveryNo(dto, errors);
        checkMarineRef(dto, errors);
        checkRemarks(dto, errors);
        checkBrokerRef(dto, errors);
        checkNetAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkVoyageRef(dto, errors);
        checkContainerCount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPortOfLoading(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkRecoveryNo(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkBrokerRef(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkNetAmount(MarineRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCurrencyCode(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkContainerCount(MarineRecoveryDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkEffectiveDate(MarineRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPortOfLoading(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkUpdatedTs(MarineRecoveryDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSettlementDate(MarineRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCurrencyCode2(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy2(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(MarineRecoveryDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate2(MarineRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
