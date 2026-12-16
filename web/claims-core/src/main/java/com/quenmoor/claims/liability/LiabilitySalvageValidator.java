/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilitySalvageValidator - generated from the policy administration domain model; maintained by hand since 2019-01-09.
 */
package com.quenmoor.claims.liability;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives liability salvage so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-12-03
 */
@Component
public class LiabilitySalvageValidator {

    public List<String> validate(LiabilitySalvageDto dto) {
        List<String> errors = new ArrayList<>();
        checkSalvageNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkPriority(dto, errors);
        checkVesselName(dto, errors);
        checkCurrencyCode(dto, errors);
        checkVoyageRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkSurveyorRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkTreatyRef(dto, errors);
        return errors;
    }

    private void checkSalvageNo(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkPriority(LiabilitySalvageDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkVesselName(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCurrencyCode(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkVoyageRef(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSurveyorRef(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(LiabilitySalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTreatyRef(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef2(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkSalvageNo2(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkSalvageNo3(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkVesselName2(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSalvageNo4(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkSalvageNo5(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getSalvageNo();
        if (value == null || value.isBlank()) {
            errors.add("Salvage no is required");
        } else if (value.length() > 12) {
            errors.add("Salvage no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(LiabilitySalvageDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkTreatyRef2(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge3(LiabilitySalvageDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
