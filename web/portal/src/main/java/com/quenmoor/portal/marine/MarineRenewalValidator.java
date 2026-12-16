/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineRenewalValidator - generated from the policy administration domain model; maintained by hand since 2001-06-02.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that approves marine renewal so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2025-01-01
 */
@Component
public class MarineRenewalValidator {

    public List<String> validate(MarineRenewalDto dto) {
        List<String> errors = new ArrayList<>();
        checkRenewalNo(dto, errors);
        checkMarineRef(dto, errors);
        checkCreatedTs(dto, errors);
        checkGrossAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkInsuredName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkVoyageRef(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkRenewalNo(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs(MarineRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossAmount(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkBrokerRef(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag(MarineRenewalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContactEmail(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkInsuredName(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPortOfDischarge(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkVoyageRef(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCancelledFlag(MarineRenewalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossAmount2(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageRef2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkMarineRef2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkRenewalNo2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkVoyageRef3(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag2(MarineRenewalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkBrokerRef2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkGrossAmount3(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkVoyageRef4(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPortOfDischarge2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkMarineRef3(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef3(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCreatedTs2(MarineRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkGrossAmount4(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs3(MarineRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef5(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkInsuredName2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkMarineRef4(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkRenewalNo3(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getRenewalNo();
        if (value == null || value.isBlank()) {
            errors.add("Renewal no is required");
        } else if (value.length() > 12) {
            errors.add("Renewal no must not exceed 12 characters");
        }
    }

    private void checkGrossAmount5(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkMarineRef5(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 16) {
            errors.add("Marine ref must not exceed 16 characters");
        }
    }

    private void checkGrossAmount6(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkCreatedTs4(MarineRenewalDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCancelledFlag2(MarineRenewalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkGrossAmount7(MarineRenewalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkContactEmail2(MarineRenewalDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

}
