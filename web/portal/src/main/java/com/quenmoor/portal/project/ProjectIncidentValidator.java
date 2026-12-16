/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ProjectIncidentValidator - generated from the policy administration domain model; maintained by hand since 2009-02-21.
 */
package com.quenmoor.portal.project;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates project incident so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2017-04-24
 */
@Component
public class ProjectIncidentValidator {

    public List<String> validate(ProjectIncidentDto dto) {
        List<String> errors = new ArrayList<>();
        checkIncidentNo(dto, errors);
        checkProjectRef(dto, errors);
        checkRatePct(dto, errors);
        checkBrokerRef(dto, errors);
        checkLineCount(dto, errors);
        checkLienFlag(dto, errors);
        checkPriority(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVoyageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVesselName(dto, errors);
        checkContainerCount(dto, errors);
        checkPerilCode(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkIncidentNo(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getIncidentNo();
        if (value == null || value.isBlank()) {
            errors.add("Incident no is required");
        } else if (value.length() > 12) {
            errors.add("Incident no must not exceed 12 characters");
        }
    }

    private void checkProjectRef(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkRatePct(ProjectIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkLienFlag(ProjectIncidentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfDischarge(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageRef(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag(ProjectIncidentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContainerCount(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedTs(ProjectIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfDischarge2(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag2(ProjectIncidentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVoyageRef2(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode2(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCreatedTs2(ProjectIncidentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef3(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPriority2(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfDischarge3(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkRatePct2(ProjectIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkBrokerRef2(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContainerCount2(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkBrokerRef3(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag3(ProjectIncidentDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPriority3(ProjectIncidentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkProjectRef2(ProjectIncidentDto dto, List<String> errors) {
        String value = dto.getProjectRef();
        if (value == null || value.isBlank()) {
            errors.add("Project ref is required");
        } else if (value.length() > 16) {
            errors.add("Project ref must not exceed 16 characters");
        }
    }

    private void checkRatePct3(ProjectIncidentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

}
