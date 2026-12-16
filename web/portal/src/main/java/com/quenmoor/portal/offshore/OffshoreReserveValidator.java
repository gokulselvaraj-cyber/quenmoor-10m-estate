/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * OffshoreReserveValidator - generated from the policy administration domain model; maintained by hand since 2008-04-18.
 */
package com.quenmoor.portal.offshore;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates offshore reserve after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1997-05-09
 */
@Component
public class OffshoreReserveValidator {

    public List<String> validate(OffshoreReserveDto dto) {
        List<String> errors = new ArrayList<>();
        checkReserveNo(dto, errors);
        checkOffshoreRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkRatePct(dto, errors);
        checkContactEmail(dto, errors);
        checkSurveyorRef(dto, errors);
        checkRemarks(dto, errors);
        checkQuantity(dto, errors);
        checkCreatedTs(dto, errors);
        checkCargoClass(dto, errors);
        checkBrokerRef(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkReserveNo(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkOffshoreRef(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount(OffshoreReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRatePct(OffshoreReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkContactEmail(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSurveyorRef(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkQuantity(OffshoreReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs(OffshoreReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoClass(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkBrokerRef(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVoyageRef(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkOffshoreRef2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getOffshoreRef();
        if (value == null || value.isBlank()) {
            errors.add("Offshore ref is required");
        } else if (value.length() > 12) {
            errors.add("Offshore ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs2(OffshoreReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContactEmail2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSurveyorRef2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs3(OffshoreReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkBrokerRef2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCargoClass2(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass3(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkDeductibleAmount2(OffshoreReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCreatedTs4(OffshoreReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs5(OffshoreReserveDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount3(OffshoreReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkVoyageRef3(OffshoreReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
