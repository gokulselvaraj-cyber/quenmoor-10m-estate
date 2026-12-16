/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectRetrocessionValidator - generated from the policy administration domain model; maintained by hand since 2000-09-13.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens project retrocession for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2015-02-18
 */
@Component
public class ProjectRetrocessionValidator {

    public List<String> validate(ProjectRetrocessionDto dto) {
        List<String> errors = new ArrayList<>();
        checkRetrocessionNo(dto, errors);
        checkProjectRef(dto, errors);
        checkPerilCode(dto, errors);
        checkRatePct(dto, errors);
        checkCancelledFlag(dto, errors);
        checkExpiryDate(dto, errors);
        checkPortOfLoading(dto, errors);
        checkVesselName(dto, errors);
        checkReserveAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkPriority(dto, errors);
        checkContactEmail(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkRetrocessionNo(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getRetrocessionNo();
        if (value == null || value.isBlank()) {
            errors.add("Retrocession no is required");
        } else if (value.length() > 12) {
            errors.add("Retrocession no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 10) {
            errors.add("Project ref must not exceed 10 characters");
        }
    }

    private void checkPerilCode(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkRatePct(ProjectRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCancelledFlag(ProjectRetrocessionDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkExpiryDate(ProjectRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPortOfLoading(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkVesselName(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkReserveAmount(ProjectRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag(ProjectRetrocessionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkSettlementDate(ProjectRetrocessionDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2001, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkPriority(ProjectRetrocessionDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount(ProjectRetrocessionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkPerilCode2(ProjectRetrocessionDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

}
