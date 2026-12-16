/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCessionValidator - generated from the policy administration domain model; maintained by hand since 2007-12-13.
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
 * Component that loads broker cession for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2014-01-05
 */
@Component
public class BrokerCessionValidator {

    public List<String> validate(BrokerCessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkCessionNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedTs(dto, errors);
        checkLienFlag(dto, errors);
        checkCargoClass(dto, errors);
        checkPerilCode(dto, errors);
        checkStatusCode(dto, errors);
        checkEffectiveDate(dto, errors);
        checkQuantity(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkCessionNo(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getCessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Cession no is required");
        } else if (value.length() > 12) {
            errors.add("Cession no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkDeductibleAmount(BrokerCessionDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRemarks(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(BrokerCessionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs(BrokerCessionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs(BrokerCessionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag(BrokerCessionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPerilCode(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStatusCode(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkEffectiveDate(BrokerCessionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkQuantity(BrokerCessionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName(BrokerCessionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
