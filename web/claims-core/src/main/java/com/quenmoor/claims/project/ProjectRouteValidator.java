/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRouteValidator - generated from the policy administration domain model; maintained by hand since 2006-03-08.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses project route for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2002-09-22
 */
@Component
public class ProjectRouteValidator {

    public List<String> validate(ProjectRouteDto dto) {
        List<String> errors = new ArrayList<>();
        checkRouteNo(dto, errors);
        checkProjectRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkGrossAmount(dto, errors);
        checkRemarks(dto, errors);
        checkPortOfLoading(dto, errors);
        checkContainerCount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkRouteNo(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkGrossWeightKg(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossAmount(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkRemarks(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkPortOfLoading(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkContainerCount(ProjectRouteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfDischarge(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTaxAmount(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount2(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPortOfLoading2(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkGrossAmount2(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfLoading3(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount2(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkProjectRef2(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount3(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkRouteNo2(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading4(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkProjectRef3(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkRouteNo3(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRouteNo();
        if (value == null || value.isBlank()) {
            errors.add("Route no is required");
        } else if (value.length() > 12) {
            errors.add("Route no must not exceed 12 characters");
        }
    }

    private void checkProjectRef4(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkTaxAmount4(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkGrossWeightKg2(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPortOfDischarge2(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg3(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPortOfLoading5(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkTaxAmount5(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkPortOfLoading6(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkRemarks2(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkRemarks3(ProjectRouteDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkTaxAmount6(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkContainerCount2(ProjectRouteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkGrossAmount3(ProjectRouteDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContainerCount3(ProjectRouteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContainerCount4(ProjectRouteDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
