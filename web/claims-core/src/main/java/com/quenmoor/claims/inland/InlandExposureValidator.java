/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandExposureValidator - generated from the policy administration domain model; maintained by hand since 2004-05-16.
 */
package com.quenmoor.claims.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens inland exposure so finance can reconcile.
 *
 * @author QNM Marine Systems
 * @since 2012-04-02
 */
@Component
public class InlandExposureValidator {

    public List<String> validate(InlandExposureDto dto) {
        List<String> errors = new ArrayList<>();
        checkExposureNo(dto, errors);
        checkInlandRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkContactEmail(dto, errors);
        checkSettlementDate(dto, errors);
        checkExpiryDate(dto, errors);
        checkPerilCode(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedTs(dto, errors);
        checkCancelledFlag(dto, errors);
        checkBrokerRef(dto, errors);
        return errors;
    }

    private void checkExposureNo(InlandExposureDto dto, List<String> errors) {
        String value = dto.getExposureNo();
        if (value == null || value.isBlank()) {
            errors.add("Exposure no is required");
        } else if (value.length() > 12) {
            errors.add("Exposure no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandExposureDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount(InlandExposureDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContactEmail(InlandExposureDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkSettlementDate(InlandExposureDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkExpiryDate(InlandExposureDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkPerilCode(InlandExposureDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge(InlandExposureDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(InlandExposureDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCancelledFlag(InlandExposureDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkBrokerRef(InlandExposureDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

}
