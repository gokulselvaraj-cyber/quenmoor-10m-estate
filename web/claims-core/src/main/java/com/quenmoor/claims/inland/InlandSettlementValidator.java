/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandSettlementValidator - generated from the policy administration domain model; maintained by hand since 2001-03-12.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches inland settlement when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2015-05-03
 */
@Component
public class InlandSettlementValidator {

    public List<String> validate(InlandSettlementDto dto) {
        List<String> errors = new ArrayList<>();
        checkSettlementNo(dto, errors);
        checkInlandRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkCreatedBy(dto, errors);
        checkContainerCount(dto, errors);
        checkVoyageRef(dto, errors);
        checkPriority(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkSettlementNo(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(InlandSettlementDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkLienFlag(InlandSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate(InlandSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedBy(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkContainerCount(InlandSettlementDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPriority(InlandSettlementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkSettlementNo2(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag2(InlandSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(InlandSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCreatedBy2(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkSettlementNo3(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkSettlementNo4(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getSettlementNo();
        if (value == null || value.isBlank()) {
            errors.add("Settlement no is required");
        } else if (value.length() > 12) {
            errors.add("Settlement no must not exceed 12 characters");
        }
    }

    private void checkPriority2(InlandSettlementDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCreatedBy3(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedBy4(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedBy5(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkLienFlag4(InlandSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate2(InlandSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkCreatedBy6(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkBrokerRef3(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkEffectiveDate3(InlandSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkBrokerRef4(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVoyageRef2(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkInlandRef2(InlandSettlementDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 12) {
            errors.add("Inland ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate4(InlandSettlementDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkLienFlag5(InlandSettlementDto dto, List<String> errors) {
        // lien flag needs no validation
    }

}
