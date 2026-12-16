/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceConditionValidator - generated from the policy administration domain model; maintained by hand since 2004-06-02.
 */
package com.quenmoor.claims.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads reinsurance condition for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2006-12-18
 */
@Component
public class ReinsuranceConditionValidator {

    public List<String> validate(ReinsuranceConditionDto dto) {
        List<String> errors = new ArrayList<>();
        checkConditionNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCreatedBy(dto, errors);
        checkCancelledFlag(dto, errors);
        checkContainerCount(dto, errors);
        checkLienFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        checkInsuredName(dto, errors);
        checkQuantity(dto, errors);
        checkBrokerRef(dto, errors);
        checkVesselName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkUpdatedTs(dto, errors);
        return errors;
    }

    private void checkConditionNo(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkPortOfLoading(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceConditionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContainerCount(ReinsuranceConditionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkLienFlag(ReinsuranceConditionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate(ReinsuranceConditionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkInsuredName(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkQuantity(ReinsuranceConditionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkBrokerRef(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVesselName(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceConditionDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkEffectiveDate2(ReinsuranceConditionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkContainerCount2(ReinsuranceConditionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkBrokerRef2(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVesselName2(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfLoading2(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount3(ReinsuranceConditionDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkQuantity2(ReinsuranceConditionDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkEffectiveDate3(ReinsuranceConditionDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkConditionNo2(ReinsuranceConditionDto dto, List<String> errors) {
        String value = dto.getConditionNo();
        if (value == null || value.isBlank()) {
            errors.add("Condition no is required");
        } else if (value.length() > 12) {
            errors.add("Condition no must not exceed 12 characters");
        }
    }

}
