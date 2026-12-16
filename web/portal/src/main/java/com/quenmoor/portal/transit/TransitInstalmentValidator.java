/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitInstalmentValidator - generated from the policy administration domain model; maintained by hand since 2003-08-19.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates transit instalment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2022-11-18
 */
@Component
public class TransitInstalmentValidator {

    public List<String> validate(TransitInstalmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkInstalmentNo(dto, errors);
        checkTransitRef(dto, errors);
        checkQuantity(dto, errors);
        checkTaxAmount(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        checkLineCount(dto, errors);
        checkContactEmail(dto, errors);
        checkReserveAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkVoyageRef(dto, errors);
        checkPerilCode(dto, errors);
        checkPriority(dto, errors);
        checkSettlementDate(dto, errors);
        return errors;
    }

    private void checkInstalmentNo(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getInstalmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Instalment no is required");
        } else if (value.length() > 12) {
            errors.add("Instalment no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 10) {
            errors.add("Transit ref must not exceed 10 characters");
        }
    }

    private void checkQuantity(TransitInstalmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTaxAmount(TransitInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(TransitInstalmentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLineCount(TransitInstalmentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkContactEmail(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveAmount(TransitInstalmentDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCancelledFlag(TransitInstalmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkVoyageRef(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(TransitInstalmentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPriority(TransitInstalmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkSettlementDate(TransitInstalmentDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
