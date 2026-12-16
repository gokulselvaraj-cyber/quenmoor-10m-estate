/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerLedgerValidator - generated from the policy administration domain model; maintained by hand since 2007-10-10.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates broker ledger after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-09-28
 */
@Component
public class BrokerLedgerValidator {

    public List<String> validate(BrokerLedgerDto dto) {
        List<String> errors = new ArrayList<>();
        checkLedgerNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkNetAmount(dto, errors);
        checkQuantity(dto, errors);
        checkExpiryDate(dto, errors);
        checkVesselName(dto, errors);
        checkLienFlag(dto, errors);
        checkPriority(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkTreatyRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCreatedTs(dto, errors);
        checkSettlementDate(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkLedgerNo(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkNetAmount(BrokerLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkQuantity(BrokerLedgerDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkExpiryDate(BrokerLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2003, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkVesselName(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkLienFlag(BrokerLedgerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority(BrokerLedgerDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossWeightKg(BrokerLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTreatyRef(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(BrokerLedgerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCreatedTs(BrokerLedgerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkSettlementDate(BrokerLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkCargoClass(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass2(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSettlementDate2(BrokerLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkBrokerRef2(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkLedgerNo2(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkExpiryDate2(BrokerLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(2004, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkExpiryDate3(BrokerLedgerDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkLienFlag2(BrokerLedgerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCargoClass3(BrokerLedgerDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkGrossWeightKg2(BrokerLedgerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
