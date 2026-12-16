/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullTariffValidator - generated from the policy administration domain model; maintained by hand since 2024-07-22.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that recalculates hull tariff once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2024-12-01
 */
@Component
public class HullTariffValidator {

    public List<String> validate(HullTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkHullRef(dto, errors);
        checkCountryCode(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedTs(dto, errors);
        checkContainerCount(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedBy(dto, errors);
        checkTreatyRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCancelledFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkDeductibleAmount(dto, errors);
        return errors;
    }

    private void checkTariffNo(HullTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullTariffDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 16) {
            errors.add("Hull ref must not exceed 16 characters");
        }
    }

    private void checkCountryCode(HullTariffDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCurrencyCode(HullTariffDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedTs(HullTariffDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkContainerCount(HullTariffDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName(HullTariffDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedBy(HullTariffDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkTreatyRef(HullTariffDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkApprovedFlag(HullTariffDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPortOfDischarge(HullTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag(HullTariffDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkReserveAmount(HullTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkDeductibleAmount(HullTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

}
