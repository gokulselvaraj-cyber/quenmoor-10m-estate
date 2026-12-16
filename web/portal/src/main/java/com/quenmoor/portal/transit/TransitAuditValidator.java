/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitAuditValidator - generated from the policy administration domain model; maintained by hand since 2024-09-04.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags transit audit before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2023-12-04
 */
@Component
public class TransitAuditValidator {

    public List<String> validate(TransitAuditDto dto) {
        List<String> errors = new ArrayList<>();
        checkAuditNo(dto, errors);
        checkTransitRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkSumInsured(dto, errors);
        checkSurveyorRef(dto, errors);
        checkRatePct(dto, errors);
        checkVesselName(dto, errors);
        checkSettlementDate(dto, errors);
        checkCreatedBy(dto, errors);
        checkContactEmail(dto, errors);
        checkStatusCode(dto, errors);
        return errors;
    }

    private void checkAuditNo(TransitAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitAuditDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef(TransitAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSumInsured(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef(TransitAuditDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkRatePct(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVesselName(TransitAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSettlementDate(TransitAuditDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCreatedBy(TransitAuditDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkContactEmail(TransitAuditDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkStatusCode(TransitAuditDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkSurveyorRef2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkAuditNo2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag2(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSumInsured2(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkStatusCode2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkVesselName2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkAuditNo3(TransitAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkSettlementDate2(TransitAuditDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkVesselName3(TransitAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTransitRef2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkTransitRef3(TransitAuditDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkRatePct2(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkSumInsured3(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName4(TransitAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCancelledFlag3(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkStatusCode3(TransitAuditDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag4(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef3(TransitAuditDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef4(TransitAuditDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured4(TransitAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName5(TransitAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkStatusCode4(TransitAuditDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCancelledFlag5(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSettlementDate3(TransitAuditDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCancelledFlag6(TransitAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkAuditNo4(TransitAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(TransitAuditDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
