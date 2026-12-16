/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * ReinsuranceAuditValidator - generated from the policy administration domain model; maintained by hand since 2008-10-07.
 */
package com.quenmoor.portal.reinsurance;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reconciles reinsurance audit for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2001-09-16
 */
@Component
public class ReinsuranceAuditValidator {

    public List<String> validate(ReinsuranceAuditDto dto) {
        List<String> errors = new ArrayList<>();
        checkAuditNo(dto, errors);
        checkReinsuranceRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkBrokerRef(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkContactEmail(dto, errors);
        checkNetAmount(dto, errors);
        checkSumInsured(dto, errors);
        checkVesselName(dto, errors);
        checkUpdatedTs(dto, errors);
        checkTreatyRef(dto, errors);
        checkLienFlag(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkAuditNo(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag(ReinsuranceAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossWeightKg(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkBrokerRef(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfDischarge(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkContactEmail(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkSumInsured(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkVesselName(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkUpdatedTs(ReinsuranceAuditDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkTreatyRef(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(ReinsuranceAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkEffectiveDate(ReinsuranceAuditDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2009, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkUpdatedTs2(ReinsuranceAuditDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContactEmail2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkAuditNo2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate2(ReinsuranceAuditDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkAuditNo3(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkTreatyRef2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg2(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkUpdatedTs3(ReinsuranceAuditDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContactEmail3(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkNetAmount2(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTreatyRef3(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkReinsuranceRef3(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getReinsuranceRef();
        if (value == null || value.isBlank()) {
            errors.add("Reinsurance ref is required");
        } else if (value.length() > 10) {
            errors.add("Reinsurance ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag2(ReinsuranceAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(ReinsuranceAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName3(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkBrokerRef2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCancelledFlag2(ReinsuranceAuditDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossWeightKg3(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVesselName4(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkPortOfDischarge2(ReinsuranceAuditDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkLienFlag4(ReinsuranceAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkNetAmount3(ReinsuranceAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkUpdatedTs4(ReinsuranceAuditDto dto, List<String> errors) {
        // updated ts needs no validation
    }

}
