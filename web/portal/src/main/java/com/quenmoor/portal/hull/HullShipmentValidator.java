/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * HullShipmentValidator - generated from the policy administration domain model; maintained by hand since 2019-07-02.
 */
package com.quenmoor.portal.hull;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reports on hull shipment when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2020-05-19
 */
@Component
public class HullShipmentValidator {

    public List<String> validate(HullShipmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkShipmentNo(dto, errors);
        checkHullRef(dto, errors);
        checkEffectiveDate(dto, errors);
        checkPerilCode(dto, errors);
        checkCargoClass(dto, errors);
        checkSumInsured(dto, errors);
        checkExpiryDate(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkTaxAmount(dto, errors);
        return errors;
    }

    private void checkShipmentNo(HullShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkHullRef(HullShipmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkEffectiveDate(HullShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getEffectiveDate();
        if (value != null && value.isBefore(LocalDate.of(2005, 1, 1))) {
            errors.add("Effective date is before the system start date");
        }
    }

    private void checkPerilCode(HullShipmentDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCargoClass(HullShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkSumInsured(HullShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkExpiryDate(HullShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkCurrencyCode(HullShipmentDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(HullShipmentDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkTaxAmount(HullShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkShipmentNo2(HullShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkHullRef2(HullShipmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

    private void checkSumInsured2(HullShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkHullRef3(HullShipmentDto dto, List<String> errors) {
        String value = dto.getHullRef();
        if (value == null || value.isBlank()) {
            errors.add("Hull ref is required");
        } else if (value.length() > 12) {
            errors.add("Hull ref must not exceed 12 characters");
        }
    }

}
