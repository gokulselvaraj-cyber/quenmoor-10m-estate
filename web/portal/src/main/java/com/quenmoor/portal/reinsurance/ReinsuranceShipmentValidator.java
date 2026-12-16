/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceShipmentValidator - generated from the policy administration domain model; maintained by hand since 2010-03-04.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts reinsurance shipment for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2018-09-26
 */
@Component
public class ReinsuranceShipmentValidator {

    public List<String> validate(ReinsuranceShipmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkShipmentNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkNetAmount(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPriority(dto, errors);
        checkContactEmail(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPerilCode(dto, errors);
        return errors;
    }

    private void checkShipmentNo(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(ReinsuranceShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkNetAmount(ReinsuranceShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate(ReinsuranceShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPriority(ReinsuranceShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSurveyorRef(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPerilCode(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedTs2(ReinsuranceShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkShipmentNo2(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkPerilCode2(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkNetAmount2(ReinsuranceShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkNetAmount3(ReinsuranceShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkEffectiveDate2(ReinsuranceShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef2(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef3(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate3(ReinsuranceShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1990, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkSurveyorRef4(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority2(ReinsuranceShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkShipmentNo3(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef4(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkShipmentNo4(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkPerilCode3(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCancelledFlag2(ReinsuranceShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag3(ReinsuranceShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkNetAmount4(ReinsuranceShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkContactEmail2(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCancelledFlag4(ReinsuranceShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkNetAmount5(ReinsuranceShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkReinsuranceRef5(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag5(ReinsuranceShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPriority3(ReinsuranceShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail3(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkShipmentNo5(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef6(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkShipmentNo6(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkShipmentNo7(ReinsuranceShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

}
