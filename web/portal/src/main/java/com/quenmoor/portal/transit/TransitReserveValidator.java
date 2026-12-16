/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitReserveValidator - generated from the policy administration domain model; maintained by hand since 2022-12-10.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts transit reserve so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2019-01-26
 */
@Component
public class TransitReserveValidator {

    public List<String> validate(TransitReserveDto dto) {
        List<String> errors = new ArrayList<>();
        checkReserveNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCountryCode(dto, errors);
        checkVoyageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkPerilCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkRatePct(dto, errors);
        checkSurveyorRef(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkReserveNo(TransitReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitReserveDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(TransitReserveDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkVoyageRef(TransitReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag(TransitReserveDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount(TransitReserveDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode(TransitReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedTs(TransitReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate(TransitReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossWeightKg(TransitReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct(TransitReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSurveyorRef(TransitReserveDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(TransitReserveDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
