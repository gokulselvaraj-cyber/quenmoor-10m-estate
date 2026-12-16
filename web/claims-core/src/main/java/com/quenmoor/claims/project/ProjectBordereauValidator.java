/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectBordereauValidator - generated from the policy administration domain model; maintained by hand since 2006-04-18.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles project bordereau when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2003-01-03
 */
@Component
public class ProjectBordereauValidator {

    public List<String> validate(ProjectBordereauDto dto) {
        List<String> errors = new ArrayList<>();
        checkBordereauNo(dto, errors);
        checkProjectRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkVoyageRef(dto, errors);
        checkInsuredName(dto, errors);
        checkBrokerRef(dto, errors);
        checkRemarks(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkBordereauNo(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(ProjectBordereauDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContactEmail(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkBrokerRef(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRemarks(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkDeductibleAmount(ProjectBordereauDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef2(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContactEmail2(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkBordereauNo2(ProjectBordereauDto dto, List<String> errors) {
        String value = dto.getBordereauNo();
        if (value == null || value.isBlank()) {
            errors.add("Bordereau no is required");
        } else if (value.length() > 12) {
            errors.add("Bordereau no must not exceed 12 characters");
        }
    }

}
