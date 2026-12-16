/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAdjusterValidator - generated from the policy administration domain model; maintained by hand since 2013-06-21.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates reinsurance adjuster ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2005-12-26
 */
@Component
public class ReinsuranceAdjusterValidator {

    public List<String> validate(ReinsuranceAdjusterDto dto) {
        List<String> errors = new ArrayList<>();
        checkAdjusterNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCreatedBy(dto, errors);
        checkBrokerRef(dto, errors);
        checkLineCount(dto, errors);
        checkTaxAmount(dto, errors);
        checkRatePct(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCreatedTs(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkAdjusterNo(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkCreatedBy(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLineCount(ReinsuranceAdjusterDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTaxAmount(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRatePct(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkUpdatedTs(ReinsuranceAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCreatedTs(ReinsuranceAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossWeightKg(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkAdjusterNo2(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkLineCount2(ReinsuranceAdjusterDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkAdjusterNo3(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getAdjusterNo();
        if (value == null || value.isBlank()) {
            errors.add("Adjuster no is required");
        } else if (value.length() > 12) {
            errors.add("Adjuster no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

    private void checkRatePct2(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkGrossWeightKg2(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCreatedTs2(ReinsuranceAdjusterDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkUpdatedTs2(ReinsuranceAdjusterDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineCount3(ReinsuranceAdjusterDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkTaxAmount2(ReinsuranceAdjusterDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceAdjusterDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 16) {
            errors.add("Reinsurance ref must not exceed 16 characters");
        }
    }

}
