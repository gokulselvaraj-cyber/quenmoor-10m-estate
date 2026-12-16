/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoCurrencyValidator - generated from the policy administration domain model; maintained by hand since 2018-12-06.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts cargo currency when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2020-02-04
 */
@Component
public class CargoCurrencyValidator {

    public List<String> validate(CargoCurrencyDto dto) {
        List<String> errors = new ArrayList<>();
        checkCurrencyNo(dto, errors);
        checkCargoRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkSumInsured(dto, errors);
        checkPerilCode(dto, errors);
        checkLienFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkContactEmail(dto, errors);
        checkTaxAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        return errors;
    }

    private void checkCurrencyNo(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkSumInsured(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPerilCode(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag(CargoCurrencyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount(CargoCurrencyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContactEmail(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkTaxAmount(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCancelledFlag(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfDischarge(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag2(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag3(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag4(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerCount2(CargoCurrencyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured2(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPortOfDischarge2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkBrokerRef2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkDeductibleAmount2(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag5(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerCount3(CargoCurrencyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCargoRef2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag6(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPerilCode2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount2(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContactEmail2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag7(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkDeductibleAmount3(CargoCurrencyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef3(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCurrencyNo2(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getCurrencyNo();
        if (value == null || value.isBlank()) {
            errors.add("Currency no is required");
        } else if (value.length() > 12) {
            errors.add("Currency no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag8(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContactEmail3(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag9(CargoCurrencyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoRef3(CargoCurrencyDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

}
