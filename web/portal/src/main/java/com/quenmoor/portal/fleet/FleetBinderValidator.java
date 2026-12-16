/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetBinderValidator - generated from the policy administration domain model; maintained by hand since 2019-10-14.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts fleet binder for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2005-11-21
 */
@Component
public class FleetBinderValidator {

    public List<String> validate(FleetBinderDto dto) {
        List<String> errors = new ArrayList<>();
        checkBinderNo(dto, errors);
        checkFleetRef(dto, errors);
        checkQuantity(dto, errors);
        checkSettlementDate(dto, errors);
        checkSumInsured(dto, errors);
        checkBrokerRef(dto, errors);
        checkLineCount(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkVoyageRef(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkBinderNo(FleetBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetBinderDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkQuantity(FleetBinderDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSettlementDate(FleetBinderDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured(FleetBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkBrokerRef(FleetBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount(FleetBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkDeductibleAmount(FleetBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef(FleetBinderDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount(FleetBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

}
