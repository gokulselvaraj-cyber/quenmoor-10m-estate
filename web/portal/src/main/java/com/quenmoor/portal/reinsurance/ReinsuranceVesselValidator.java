/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceVesselValidator - generated from the policy administration domain model; maintained by hand since 2007-05-12.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance vessel so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2006-01-04
 */
@Component
public class ReinsuranceVesselValidator {

    public List<String> validate(ReinsuranceVesselDto dto) {
        List<String> errors = new ArrayList<>();
        checkVesselNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkCountryCode(dto, errors);
        checkBrokerRef(dto, errors);
        checkTaxAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkRatePct(dto, errors);
        checkCreatedTs(dto, errors);
        checkSumInsured(dto, errors);
        checkCreatedBy(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkVesselNo(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkGrossAmount(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCountryCode(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkTaxAmount(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTreatyRef(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkRatePct(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkCreatedTs(ReinsuranceVesselDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSumInsured(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkCreatedBy(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkNetAmount(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTaxAmount2(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount3(ReinsuranceVesselDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkVesselNo2(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(ReinsuranceVesselDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTreatyRef2(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkTreatyRef3(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkTreatyRef4(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVesselNo3(ReinsuranceVesselDto dto, List<String> errors) {
        String value = dto.getVesselNo();
        if (value == null || value.isBlank()) {
            errors.add("Vessel no is required");
        } else if (value.length() > 12) {
            errors.add("Vessel no must not exceed 12 characters");
        }
    }

}
