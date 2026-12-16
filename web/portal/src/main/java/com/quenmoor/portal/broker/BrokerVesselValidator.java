/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerVesselValidator - generated from the policy administration domain model; maintained by hand since 2019-05-02.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags broker vessel before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2005-07-02
 */
@Component
public class BrokerVesselValidator {

    public List<String> validate(BrokerVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkEffectiveDate(dto, errors);
        checkUpdatedTs(dto, errors);
        checkPriority(dto, errors);
        checkApprovedFlag(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkCargoClass(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkVesselNo(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkEffectiveDate(BrokerVesselDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs(BrokerVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority(BrokerVesselDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag(BrokerVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkDeductibleAmount(BrokerVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkContactEmail(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCargoClass(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTaxAmount(BrokerVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount2(BrokerVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkUpdatedTs2(BrokerVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContactEmail2(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkUpdatedTs3(BrokerVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkApprovedFlag2(BrokerVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkTaxAmount3(BrokerVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkEffectiveDate2(BrokerVesselDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkApprovedFlag3(BrokerVesselDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCurrencyCode2(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCargoClass2(BrokerVesselDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
