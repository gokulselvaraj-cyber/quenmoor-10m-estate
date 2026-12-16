/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReconciliationValidator - generated from the policy administration domain model; maintained by hand since 2001-11-14.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts broker reconciliation for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2005-08-07
 */
@Component
public class BrokerReconciliationValidator {

    public List<String> validate(BrokerReconciliationDto dto) {
        List<String> errors = new ArrayList<>();
        checkReconciliationNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkRatePct(dto, errors);
        checkUpdatedTs(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkReconciliationNo(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCancelledFlag(BrokerReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRatePct(BrokerReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkUpdatedTs(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkRatePct2(BrokerReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef2(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag2(BrokerReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag2(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReconciliationNo2(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkLienFlag3(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReconciliationNo3(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkLienFlag4(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfDischarge2(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRatePct3(BrokerReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVoyageRef2(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkRatePct4(BrokerReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkUpdatedTs2(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkBrokerRef3(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef3(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag5(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag6(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkUpdatedTs3(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkBrokerRef4(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkReconciliationNo4(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkLienFlag7(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCancelledFlag3(BrokerReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfDischarge3(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef2(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag4(BrokerReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef5(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkPortOfDischarge4(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageRef4(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorRef3(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReconciliationNo5(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef4(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkReconciliationNo6(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getReconciliationNo();
        if (value == null || value.isBlank()) {
            errors.add("Reconciliation no is required");
        } else if (value.length() > 12) {
            errors.add("Reconciliation no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs4(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkRatePct5(BrokerReconciliationDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCancelledFlag5(BrokerReconciliationDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkUpdatedTs5(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs6(BrokerReconciliationDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLienFlag8(BrokerReconciliationDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfDischarge5(BrokerReconciliationDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
