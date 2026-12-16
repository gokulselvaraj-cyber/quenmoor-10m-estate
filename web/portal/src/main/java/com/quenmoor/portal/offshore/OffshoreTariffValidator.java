/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreTariffValidator - generated from the policy administration domain model; maintained by hand since 2023-08-05.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles offshore tariff for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2017-02-12
 */
@Component
public class OffshoreTariffValidator {

    public List<String> validate(OffshoreTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkContainerCount(dto, errors);
        checkTaxAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkExpiryDate(dto, errors);
        checkLineCount(dto, errors);
        checkVesselName(dto, errors);
        checkContactEmail(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkTariffNo(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkPortOfLoading(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfDischarge(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContainerCount(OffshoreTariffDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkTaxAmount(OffshoreTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs(OffshoreTariffDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkExpiryDate(OffshoreTariffDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount(OffshoreTariffDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContactEmail(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkBrokerRef(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 10) {
            errors.add("Offshore ref must not exceed 10 characters");
        }
    }

    private void checkPortOfDischarge2(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkBrokerRef2(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTariffNo2(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkTariffNo3(OffshoreTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

}
