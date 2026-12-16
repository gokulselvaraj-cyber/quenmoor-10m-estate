/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRecoveryValidator - generated from the policy administration domain model; maintained by hand since 2010-06-14.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives project recovery for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2020-07-05
 */
@Component
public class ProjectRecoveryValidator {

    public List<String> validate(ProjectRecoveryDto dto) {
        List<String> errors = new ArrayList<>();
        checkRecoveryNo(dto, errors);
        checkProjectRef(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPriority(dto, errors);
        checkApprovedFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkContainerCount(dto, errors);
        checkVesselName(dto, errors);
        checkLienFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkCargoClass(dto, errors);
        checkEffectiveDate(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkRecoveryNo(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getRecoveryNo();
        if (value == null || value.isBlank()) {
            errors.add("Recovery no is required");
        } else if (value.length() > 12) {
            errors.add("Recovery no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPriority(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag(ProjectRecoveryDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkGrossAmount(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPortOfDischarge(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContainerCount(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag(ProjectRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCargoClass(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkEffectiveDate(ProjectRecoveryDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkVesselName2(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkGrossAmount2(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVesselName3(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkApprovedFlag2(ProjectRecoveryDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkProjectRef2(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 12) {
            errors.add("Project ref must not exceed 12 characters");
        }
    }

    private void checkVesselName4(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkReserveAmount2(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority2(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkApprovedFlag3(ProjectRecoveryDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(ProjectRecoveryDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkGrossAmount3(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkGrossAmount4(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVesselName5(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge2(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkPriority3(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCargoClass2(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkLienFlag2(ProjectRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName6(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag3(ProjectRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfDischarge3(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef2(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossAmount5(ProjectRecoveryDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSurveyorRef3(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass4(ProjectRecoveryDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPriority4(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContainerCount2(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContainerCount3(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkApprovedFlag5(ProjectRecoveryDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag4(ProjectRecoveryDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount4(ProjectRecoveryDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

}
