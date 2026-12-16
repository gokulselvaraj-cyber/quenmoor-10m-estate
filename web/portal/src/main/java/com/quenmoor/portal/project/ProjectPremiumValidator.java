/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectPremiumValidator - generated from the policy administration domain model; maintained by hand since 2006-08-21.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that re-rates project premium when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1997-01-22
 */
@Component
public class ProjectPremiumValidator {

    public List<String> validate(ProjectPremiumDto dto) {
        List<String> errors = new ArrayList<>();
        checkPremiumNo(dto, errors);
        checkProjectRef(dto, errors);
        checkLienFlag(dto, errors);
        checkNetAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkSettlementDate(dto, errors);
        checkCargoClass(dto, errors);
        checkSumInsured(dto, errors);
        checkPortOfLoading(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkPremiumNo(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSurveyorRef(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSettlementDate(ProjectPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSumInsured(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPortOfLoading(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(ProjectPremiumDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading2(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef2(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass2(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkNetAmount2(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkProjectRef2(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag2(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate2(ProjectPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured2(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPremiumNo2(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkNetAmount3(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCancelledFlag2(ProjectPremiumDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoClass3(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkProjectRef3(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkSettlementDate3(ProjectPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2006, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured3(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkSurveyorRef3(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkProjectRef4(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag3(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPremiumNo3(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPremiumNo();
        if (value == null || value.isBlank()) {
            errors.add("Premium no is required");
        } else if (value.length() > 12) {
            errors.add("Premium no must not exceed 12 characters");
        }
    }

    private void checkCargoClass4(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkNetAmount4(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkLienFlag4(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSettlementDate4(ProjectPremiumDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkSumInsured4(ProjectPremiumDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLienFlag5(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfLoading3(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef4(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading4(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkPortOfLoading5(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkCargoClass5(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag6(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag7(ProjectPremiumDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkProjectRef5(ProjectPremiumDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

}
