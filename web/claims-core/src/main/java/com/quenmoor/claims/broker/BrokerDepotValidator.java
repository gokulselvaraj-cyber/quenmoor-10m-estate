/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerDepotValidator - generated from the policy administration domain model; maintained by hand since 2011-08-11.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives broker depot when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2003-04-07
 */
@Component
public class BrokerDepotValidator {

    public List<String> validate(BrokerDepotDto dto) {
        List<String> errors = new ArrayList<>();
        checkDepotNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkPortOfLoading(dto, errors);
        checkApprovedFlag(dto, errors);
        checkLineCount(dto, errors);
        checkRemarks(dto, errors);
        checkCancelledFlag(dto, errors);
        checkGrossAmount(dto, errors);
        checkNetAmount(dto, errors);
        checkTreatyRef(dto, errors);
        checkEffectiveDate(dto, errors);
        return errors;
    }

    private void checkDepotNo(BrokerDepotDto dto, List<String> errors) {
        String value = dto.getDepotNo();
        if (value == null || value.isBlank()) {
            errors.add("Depot no is required");
        } else if (value.length() > 12) {
            errors.add("Depot no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerDepotDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 16) {
            errors.add("Broker ref must not exceed 16 characters");
        }
    }

    private void checkPortOfLoading(BrokerDepotDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkApprovedFlag(BrokerDepotDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkLineCount(BrokerDepotDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkRemarks(BrokerDepotDto dto, List<String> errors) {
        String value = dto.getRemarks();
        if (value == null || value.isBlank()) {
            errors.add("Remarks is required");
        } else if (value.length() > 120) {
            errors.add("Remarks must not exceed 120 characters");
        }
    }

    private void checkCancelledFlag(BrokerDepotDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossAmount(BrokerDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkNetAmount(BrokerDepotDto dto, List<String> errors) {
        BigDecimal value = dto.getNetAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Net amount must not be negative");
        }
    }

    private void checkTreatyRef(BrokerDepotDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(BrokerDepotDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2000, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

}
