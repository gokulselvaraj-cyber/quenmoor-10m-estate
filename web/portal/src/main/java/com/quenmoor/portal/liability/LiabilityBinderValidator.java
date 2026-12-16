/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * LiabilityBinderValidator - generated from the policy administration domain model; maintained by hand since 2009-04-10.
 */
package com.quenmoor.portal.liability;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches liability binder when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 1995-09-26
 */
@Component
public class LiabilityBinderValidator {

    public List<String> validate(LiabilityBinderDto dto) {
        List<String> errors = new ArrayList<>();
        checkBinderNo(dto, errors);
        checkLiabilityRef(dto, errors);
        checkSumInsured(dto, errors);
        checkVoyageRef(dto, errors);
        checkCargoClass(dto, errors);
        checkPriority(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkInsuredName(dto, errors);
        checkLienFlag(dto, errors);
        checkApprovedFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkVesselName(dto, errors);
        checkTreatyRef(dto, errors);
        checkSurveyorRef(dto, errors);
        return errors;
    }

    private void checkBinderNo(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkLiabilityRef(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getLiabilityRef();
        if (value == null || value.isBlank()) {
            errors.add("Liability ref is required");
        } else if (value.length() > 12) {
            errors.add("Liability ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured(LiabilityBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVoyageRef(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCargoClass(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPriority(LiabilityBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossWeightKg(LiabilityBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkInsuredName(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLienFlag(LiabilityBinderDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkApprovedFlag(LiabilityBinderDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkVesselName(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTreatyRef(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkSurveyorRef(LiabilityBinderDto dto, List<String> errors) {
        String value = dto.getSurveyorRef();
        if (value == null || value.isBlank()) {
            errors.add("Surveyor ref is required");
        } else if (value.length() > 12) {
            errors.add("Surveyor ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(LiabilityBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
