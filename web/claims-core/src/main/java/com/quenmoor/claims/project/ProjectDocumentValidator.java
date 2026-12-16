/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectDocumentValidator - generated from the policy administration domain model; maintained by hand since 2021-10-26.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates project document after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1999-12-04
 */
@Component
public class ProjectDocumentValidator {

    public List<String> validate(ProjectDocumentDto dto) {
        List<String> errors = new ArrayList<>();
        checkDocumentNo(dto, errors);
        checkProjectRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedBy(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkNetAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkRemarks(dto, errors);
        checkBrokerRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkCreatedTs(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkDocumentNo(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(ProjectDocumentDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSumInsured(ProjectDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkNetAmount(ProjectDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCancelledFlag(ProjectDocumentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkRemarks(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkBrokerRef(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTaxAmount(ProjectDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs(ProjectDocumentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity(ProjectDocumentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs2(ProjectDocumentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs3(ProjectDocumentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkInsuredName2(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkDocumentNo2(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkDocumentNo3(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag2(ProjectDocumentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkTaxAmount2(ProjectDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkProjectRef2(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkProjectRef3(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag3(ProjectDocumentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkQuantity2(ProjectDocumentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkDocumentNo4(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getDocumentNo();
        if (value == null || value.isBlank()) {
            errors.add("Document no is required");
        } else if (value.length() > 12) {
            errors.add("Document no must not exceed 12 characters");
        }
    }

    private void checkCreatedTs4(ProjectDocumentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount3(ProjectDocumentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRemarks2(ProjectDocumentDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

}
