/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerInspectionValidator - generated from the policy administration domain model; maintained by hand since 2017-06-09.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads broker inspection for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2004-02-04
 */
@Component
public class BrokerInspectionValidator {

    public List<String> validate(BrokerInspectionDto dto) {
        List<String> errors = new ArrayList<>();
        checkInspectionNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkQuantity(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCreatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkContainerCount(dto, errors);
        checkSumInsured(dto, errors);
        checkTaxAmount(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkInspectionNo(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity(BrokerInspectionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag(BrokerInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedTs(BrokerInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCountryCode(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkContainerCount(BrokerInspectionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkSumInsured(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTaxAmount(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkReserveAmount(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkInsuredName2(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkReserveAmount2(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCountryCode2(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs2(BrokerInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount3(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSumInsured2(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCancelledFlag2(BrokerInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkBrokerRef2(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount2(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkInspectionNo2(BrokerInspectionDto dto, List<String> errors) {
        String value = dto.getInspectionNo();
        if (value == null || value.isBlank()) {
            errors.add("Inspection no is required");
        } else if (value.length() > 12) {
            errors.add("Inspection no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount3(BrokerInspectionDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkQuantity2(BrokerInspectionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag3(BrokerInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag4(BrokerInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag5(BrokerInspectionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCreatedTs3(BrokerInspectionDto dto, List<String> errors) {
        // created ts needs no validation
    }

}
