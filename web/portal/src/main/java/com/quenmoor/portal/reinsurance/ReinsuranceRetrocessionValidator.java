/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceRetrocessionValidator - generated from the policy administration domain model; maintained by hand since 2006-03-12.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts reinsurance retrocession for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2004-08-12
 */
@Component
public class ReinsuranceRetrocessionValidator {

    public List<String> validate(ReinsuranceRetrocessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkRetrocessionNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkInsuredName(dto, errors);
        checkNetAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkUpdatedTs(dto, errors);
        checkExpiryDate(dto, errors);
        checkQuantity(dto, errors);
        checkSumInsured(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkRetrocessionNo(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkNetAmount(ReinsuranceRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTreatyRef(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag(ReinsuranceRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceRetrocessionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate(ReinsuranceRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkQuantity(ReinsuranceRetrocessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSumInsured(ReinsuranceRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVoyageRef(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkNetAmount2(ReinsuranceRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkRetrocessionNo2(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(ReinsuranceRetrocessionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSumInsured2(ReinsuranceRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag2(ReinsuranceRetrocessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
