/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoAuditValidator - generated from the policy administration domain model; maintained by hand since 2001-01-12.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts cargo audit so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 1996-05-06
 */
@Component
public class CargoAuditValidator {

    public List<String> validate(CargoAuditDto dto) {
        List<String> errors = new ArrayList<>();
        checkAuditNo(dto, errors);
        checkCargoRef(dto, errors);
        checkLienFlag(dto, errors);
        checkCountryCode(dto, errors);
        checkSettlementDate(dto, errors);
        checkReserveAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVesselName(dto, errors);
        checkEffectiveDate(dto, errors);
        checkNetAmount(dto, errors);
        return errors;
    }

    private void checkAuditNo(CargoAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoAuditDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 12) {
            errors.add("Cargo ref must not exceed 12 characters");
        }
    }

    private void checkLienFlag(CargoAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode(CargoAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkSettlementDate(CargoAuditDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1999, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkReserveAmount(CargoAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkBrokerRef(CargoAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName(CargoAuditDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag(CargoAuditDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVesselName(CargoAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkEffectiveDate(CargoAuditDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount(CargoAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkLienFlag2(CargoAuditDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCountryCode2(CargoAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkAuditNo2(CargoAuditDto dto, List<String> errors) {
        String value = dto.getAuditNo();
        if (value == null || value.isBlank()) {
            errors.add("Audit no is required");
        } else if (value.length() > 12) {
            errors.add("Audit no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef2(CargoAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName2(CargoAuditDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate2(CargoAuditDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkEffectiveDate2(CargoAuditDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(1992, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkNetAmount2(CargoAuditDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkCountryCode3(CargoAuditDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef3(CargoAuditDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkInsuredName3(CargoAuditDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkVesselName2(CargoAuditDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkInsuredName4(CargoAuditDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkApprovedFlag2(CargoAuditDto dto, List<String> errors) {
        // approved flag needs no validation
    }

}
