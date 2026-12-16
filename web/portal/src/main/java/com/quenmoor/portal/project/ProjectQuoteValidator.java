/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectQuoteValidator - generated from the policy administration domain model; maintained by hand since 2025-04-18.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses project quote after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 1994-08-20
 */
@Component
public class ProjectQuoteValidator {

    public List<String> validate(ProjectQuoteDto dto) {
        List<String> errors = new ArrayList<>();
        checkQuoteNo(dto, errors);
        checkProjectRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkVesselName(dto, errors);
        checkCargoClass(dto, errors);
        checkCreatedBy(dto, errors);
        checkPriority(dto, errors);
        checkCurrencyCode(dto, errors);
        checkRemarks(dto, errors);
        checkSumInsured(dto, errors);
        checkQuantity(dto, errors);
        return errors;
    }

    private void checkQuoteNo(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkTaxAmount(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkVesselName(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCargoClass(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCreatedBy(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkPriority(ProjectQuoteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCurrencyCode(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkRemarks(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkSumInsured(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkQuantity(ProjectQuoteDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedBy2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCreatedBy3(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkProjectRef2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkVesselName2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkQuoteNo2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkQuoteNo3(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkQuantity2(ProjectQuoteDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName3(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedBy4(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkQuoteNo4(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkTaxAmount2(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedBy5(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkRemarks2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkQuoteNo5(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount3(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkSumInsured3(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkProjectRef3(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkPriority2(ProjectQuoteDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTaxAmount4(ProjectQuoteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCargoClass2(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkVesselName4(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkRemarks3(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkVesselName5(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkQuoteNo6(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkQuoteNo7(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getQuoteNo();
        if (value == null || value.isBlank()) {
            errors.add("Quote no is required");
        } else if (value.length() > 12) {
            errors.add("Quote no must not exceed 12 characters");
        }
    }

    private void checkVesselName6(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedBy6(ProjectQuoteDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
