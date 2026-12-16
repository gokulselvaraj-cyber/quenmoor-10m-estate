/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityHoldValidator - generated from the policy administration domain model; maintained by hand since 1999-10-21.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on liability hold for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2003-03-26
 */
@Component
public class LiabilityHoldValidator {

    public List<String> validate(LiabilityHoldDto dto) {
        List<String> errors = new ArrayList<>();
        checkHoldNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkLienFlag(dto, errors);
        checkPriority(dto, errors);
        checkUpdatedTs(dto, errors);
        checkSurveyorRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkStatusCode(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkHoldNo(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getHoldNo();
        if (value == null || value.isBlank()) {
            errors.add("Hold no is required");
        } else if (value.length() > 12) {
            errors.add("Hold no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(LiabilityHoldDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority(LiabilityHoldDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkUpdatedTs(LiabilityHoldDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkSurveyorRef(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkPortOfLoading(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkStatusCode(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkVesselName(LiabilityHoldDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
