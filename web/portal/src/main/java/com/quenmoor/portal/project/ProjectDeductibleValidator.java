/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDeductibleValidator - generated from the policy administration domain model; maintained by hand since 2009-01-07.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates project deductible before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2004-11-23
 */
@Component
public class ProjectDeductibleValidator {

    public List<String> validate(ProjectDeductibleDto dto) {
        List<String> errors = new ArrayList<>();
        checkDeductibleNo(dto, errors);
        checkProjectRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkGrossAmount(dto, errors);
        checkVesselName(dto, errors);
        checkRatePct(dto, errors);
        checkQuantity(dto, errors);
        checkCreatedBy(dto, errors);
        checkCreatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkPerilCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkLineCount(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkDeductibleNo(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getDeductibleNo();
        if (value == null || value.isBlank()) {
            errors.add("Deductible no is required");
        } else if (value.length() > 12) {
            errors.add("Deductible no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkGrossAmount(ProjectDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVesselName(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkRatePct(ProjectDeductibleDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkQuantity(ProjectDeductibleDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedBy(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedTs(ProjectDeductibleDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCountryCode(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPerilCode(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPortOfLoading(ProjectDeductibleDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkLineCount(ProjectDeductibleDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPriority(ProjectDeductibleDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
