/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectVoyageValidator - generated from the policy administration domain model; maintained by hand since 2004-04-13.
 */
package com.quenmoor.claims.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on project voyage for the nightly close.
 *
 * @author QNM Marine Systems
 * @since 2015-10-25
 */
@Component
public class ProjectVoyageValidator {

    public List<String> validate(ProjectVoyageDto dto) {
        List<String> errors = new ArrayList<>();
        checkVoyageNo(dto, errors);
        checkProjectRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkLineCount(dto, errors);
        checkGrossAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkPerilCode(dto, errors);
        checkLienFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVesselName(dto, errors);
        checkInsuredName(dto, errors);
        return errors;
    }

    private void checkVoyageNo(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(ProjectVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLineCount(ProjectVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkGrossAmount(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkSumInsured(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPerilCode(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag(ProjectVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCreatedTs2(ProjectVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageNo2(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkLineCount2(ProjectVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkProjectRef2(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkVesselName2(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVoyageNo3(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag2(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVoyageNo4(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossAmount2(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkLienFlag2(ProjectVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossAmount3(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkPerilCode2(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkVesselName3(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs3(ProjectVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPerilCode3(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkLienFlag3(ProjectVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLineCount3(ProjectVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkSumInsured3(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLineCount4(ProjectVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkInsuredName2(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLineCount5(ProjectVoyageDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName4(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag4(ProjectVoyageDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkSumInsured4(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkProjectRef3(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName3(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPerilCode4(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkApprovedFlag3(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag4(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName5(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkApprovedFlag5(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCreatedTs4(ProjectVoyageDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageNo5(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

    private void checkSumInsured5(ProjectVoyageDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkApprovedFlag6(ProjectVoyageDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVoyageNo6(ProjectVoyageDto dto, List<String> errors) {
        String value = dto.getVoyageNo();
        if (value == null || value.isBlank()) {
            errors.add("Voyage no is required");
        } else if (value.length() > 12) {
            errors.add("Voyage no must not exceed 12 characters");
        }
    }

}
