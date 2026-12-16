/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitTariffValidator - generated from the policy administration domain model; maintained by hand since 1996-09-14.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives transit tariff for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 1996-10-18
 */
@Component
public class TransitTariffValidator {

    public List<String> validate(TransitTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkTransitRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkExpiryDate(dto, errors);
        checkLineCount(dto, errors);
        checkQuantity(dto, errors);
        checkPriority(dto, errors);
        checkContactEmail(dto, errors);
        checkBrokerRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkTariffNo(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(TransitTariffDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCountryCode(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkExpiryDate(TransitTariffDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLineCount(TransitTariffDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkQuantity(TransitTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority(TransitTariffDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail(TransitTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkBrokerRef(TransitTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfLoading(TransitTariffDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCurrencyCode(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCargoClass(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLineCount2(TransitTariffDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkQuantity2(TransitTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkLineCount3(TransitTariffDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkApprovedFlag2(TransitTariffDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTariffNo2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkTransitRef2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 12) {
            errors.add("Transit ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTariffNo3(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkTariffNo4(TransitTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag3(TransitTariffDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity3(TransitTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCargoClass2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkBrokerRef2(TransitTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
