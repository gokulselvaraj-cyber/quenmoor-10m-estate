/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandDocumentValidator - generated from the policy administration domain model; maintained by hand since 2006-08-22.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that extracts inland document for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2014-02-02
 */
@Component
public class InlandDocumentValidator {

    public List<String> validate(InlandDocumentDto dto) {
        List<String> errors = new ArrayList<>();
        checkDocumentNo(dto, errors);
        checkInlandRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkLienFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        checkBrokerRef(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkDocumentNo(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount(InlandDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag(InlandDocumentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSurveyorRef(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkVesselName(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(InlandDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkBrokerRef(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPriority(InlandDocumentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(InlandDocumentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured2(InlandDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag2(InlandDocumentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkDocumentNo2(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag3(InlandDocumentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkBrokerRef2(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInlandRef2(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkDocumentNo3(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount2(InlandDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSurveyorRef2(InlandDocumentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
