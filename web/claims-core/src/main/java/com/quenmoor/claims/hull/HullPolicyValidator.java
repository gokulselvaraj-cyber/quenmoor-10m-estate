/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullPolicyValidator - generated from the policy administration domain model; maintained by hand since 1999-03-07.
 */
package com.quenmoor.claims.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull policy for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2024-01-21
 */
@Component
public class HullPolicyValidator {

    public List<String> validate(HullPolicyDto dto) {
        List<String> errors = new ArrayList<>();
        checkPolicyNo(dto, errors);
        checkHullRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkReserveAmount(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLienFlag(dto, errors);
        checkPortOfLoading(dto, errors);
        checkSumInsured(dto, errors);
        checkLineCount(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkPolicyNo(HullPolicyDto dto, List<String> errors) {
        String value = dto.getPolicyNo();
        if (value == null || value.isBlank()) {
            errors.add("Policy no is required");
        } else if (value.length() > 12) {
            errors.add("Policy no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullPolicyDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(HullPolicyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount(HullPolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs(HullPolicyDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkReserveAmount(HullPolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag(HullPolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag(HullPolicyDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPortOfLoading(HullPolicyDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSumInsured(HullPolicyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkLineCount(HullPolicyDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkBrokerRef(HullPolicyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkApprovedFlag2(HullPolicyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef2(HullPolicyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkBrokerRef3(HullPolicyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
