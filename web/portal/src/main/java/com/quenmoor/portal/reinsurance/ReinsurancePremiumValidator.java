/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsurancePremiumValidator - generated from the policy administration domain model; maintained by hand since 2007-07-08.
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
 * Component that enriches reinsurance premium once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-09-06
 */
@Component
public class ReinsurancePremiumValidator {

    public List<String> validate(ReinsurancePremiumDto dto) {
        List<String> errors = new ArrayList<>();
        checkPremiumNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkContactEmail(dto, errors);
        checkEffectiveDate(dto, errors);
        checkVoyageRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkTaxAmount(dto, errors);
        checkPerilCode(dto, errors);
        checkCountryCode(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkCreatedTs(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossAmount(dto, errors);
        return errors;
    }

    private void checkPremiumNo(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkContactEmail(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkEffectiveDate(ReinsurancePremiumDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1991, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkVoyageRef(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedBy(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(ReinsurancePremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPerilCode(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCountryCode(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkGrossWeightKg(ReinsurancePremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs(ReinsurancePremiumDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInsuredName(ReinsurancePremiumDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount(ReinsurancePremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

}
