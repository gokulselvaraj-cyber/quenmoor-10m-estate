/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandTariffValidator - generated from the policy administration domain model; maintained by hand since 2013-05-14.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives inland tariff when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2023-09-17
 */
@Component
public class InlandTariffValidator {

    public List<String> validate(InlandTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkInlandRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkEffectiveDate(dto, errors);
        checkInsuredName(dto, errors);
        checkLienFlag(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkContactEmail(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkTariffNo(InlandTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandTariffDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkTreatyRef(InlandTariffDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(InlandTariffDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkEffectiveDate(InlandTariffDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInsuredName(InlandTariffDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLienFlag(InlandTariffDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossWeightKg(InlandTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkContactEmail(InlandTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkPriority(InlandTariffDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
