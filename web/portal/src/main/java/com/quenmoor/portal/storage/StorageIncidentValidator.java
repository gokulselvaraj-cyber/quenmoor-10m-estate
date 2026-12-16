/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * StorageIncidentValidator - generated from the policy administration domain model; maintained by hand since 2016-12-01.
 */
package com.quenmoor.portal.storage;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses storage incident for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2009-11-22
 */
@Component
public class StorageIncidentValidator {

    public List<String> validate(StorageIncidentDto dto) {
        List<String> errors = new ArrayList<>();
        checkIncidentNo(dto, errors);
        checkStorageRef(dto, errors);
        checkInsuredName(dto, errors);
        checkTaxAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCreatedBy(dto, errors);
        checkRatePct(dto, errors);
        checkQuantity(dto, errors);
        checkPerilCode(dto, errors);
        checkTreatyRef(dto, errors);
        checkStatusCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkIncidentNo(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkStorageRef(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount(StorageIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkApprovedFlag(StorageIncidentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCreatedBy(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkRatePct(StorageIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity(StorageIncidentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPerilCode(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTreatyRef(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkStatusCode(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(StorageIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkDeductibleAmount(StorageIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkIncidentNo2(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkDeductibleAmount2(StorageIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPerilCode2(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkStorageRef2(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getStorageRef();
        if (value == null || value.isBlank()) {
            errors.add("Storage ref is required");
        } else if (value.length() > 16) {
            errors.add("Storage ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef2(StorageIncidentDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

}
