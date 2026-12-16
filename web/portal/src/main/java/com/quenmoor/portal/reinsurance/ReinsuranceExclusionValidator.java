/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceExclusionValidator - generated from the policy administration domain model; maintained by hand since 2003-08-20.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts reinsurance exclusion so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-01-27
 */
@Component
public class ReinsuranceExclusionValidator {

    public List<String> validate(ReinsuranceExclusionDto dto) {
        List<String> errors = new ArrayList<>();
        checkExclusionNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkRemarks(dto, errors);
        checkLienFlag(dto, errors);
        checkTreatyRef(dto, errors);
        checkContactEmail(dto, errors);
        checkNetAmount(dto, errors);
        checkInsuredName(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkApprovedFlag(dto, errors);
        checkBrokerRef(dto, errors);
        checkRatePct(dto, errors);
        checkReserveAmount(dto, errors);
        return errors;
    }

    private void checkExclusionNo(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getExclusionNo();
        if (value == null || value.isBlank()) {
            errors.add("Exclusion no is required");
        } else if (value.length() > 12) {
            errors.add("Exclusion no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkRemarks(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkLienFlag(ReinsuranceExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyRef(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkContactEmail(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkInsuredName(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossWeightKg(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag(ReinsuranceExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkBrokerRef(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkRatePct(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkReserveAmount(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount2(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkApprovedFlag2(ReinsuranceExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLienFlag2(ReinsuranceExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(ReinsuranceExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExclusionNo2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getExclusionNo();
        if (value == null || value.isBlank()) {
            errors.add("Exclusion no is required");
        } else if (value.length() > 12) {
            errors.add("Exclusion no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTreatyRef2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 12) {
            errors.add("Reinsurance ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg3(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg4(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag3(ReinsuranceExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkReserveAmount3(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLienFlag4(ReinsuranceExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkGrossWeightKg5(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkApprovedFlag4(ReinsuranceExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkRemarks2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkBrokerRef2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkLienFlag5(ReinsuranceExclusionDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkExclusionNo3(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getExclusionNo();
        if (value == null || value.isBlank()) {
            errors.add("Exclusion no is required");
        } else if (value.length() > 12) {
            errors.add("Exclusion no must not exceed 12 characters");
        }
    }

    private void checkContactEmail2(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkRatePct2(ReinsuranceExclusionDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkInsuredName3(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag5(ReinsuranceExclusionDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkContactEmail3(ReinsuranceExclusionDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
