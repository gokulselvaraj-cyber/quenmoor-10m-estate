/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySurveyorValidator - generated from the policy administration domain model; maintained by hand since 2018-05-09.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that flags liability surveyor after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2025-07-27
 */
@Component
public class LiabilitySurveyorValidator {

    public List<String> validate(LiabilitySurveyorDto dto) {
        List<String> errors = new ArrayList<>();
        checkSurveyorNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkSurveyorRef(dto, errors);
        checkVesselName(dto, errors);
        checkVoyageRef(dto, errors);
        checkRemarks(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkSurveyorNo(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount(LiabilitySurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorRef(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkVesselName(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVoyageRef(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkRemarks(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkContainerCount(LiabilitySurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVesselName3(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkApprovedFlag2(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContainerCount2(LiabilitySurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount2(LiabilitySurveyorDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkSurveyorNo2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSurveyorNo3(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLiabilityRef2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkApprovedFlag3(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSurveyorNo4(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag4(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName4(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContainerCount3(LiabilitySurveyorDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName5(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkRemarks2(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkVesselName6(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSurveyorNo5(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef4(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag5(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkApprovedFlag6(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLiabilityRef3(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkSurveyorRef3(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef4(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 10) {
            errors.add("Liability ref must not exceed 10 characters");
        }
    }

    private void checkVoyageRef5(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag7(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSurveyorNo6(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorNo();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor no is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor no must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag8(LiabilitySurveyorDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName7(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSurveyorRef4(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef5(LiabilitySurveyorDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

}
