/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoInvoiceValidator - generated from the policy administration domain model; maintained by hand since 2016-08-17.
 */
package com.quenmoor.claims.cargo;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates cargo invoice when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 1994-10-04
 */
@Component
public class CargoInvoiceValidator {

    public List<String> validate(CargoInvoiceDto dto) {
        List<String> errors = new ArrayList<>();
        checkInvoiceNo(dto, errors);
        checkCargoRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkPriority(dto, errors);
        checkLienFlag(dto, errors);
        checkVoyageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkCreatedTs(dto, errors);
        checkPerilCode(dto, errors);
        checkInsuredName(dto, errors);
        checkTaxAmount(dto, errors);
        checkQuantity(dto, errors);
        checkCurrencyCode(dto, errors);
        checkContainerCount(dto, errors);
        return errors;
    }

    private void checkInvoiceNo(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getInvoiceNo();
        if (value == null || value.isBlank()) {
            errors.add("Invoice no is required");
        } else if (value.length() > 12) {
            errors.add("Invoice no must not exceed 12 characters");
        }
    }

    private void checkCargoRef(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getCargoRef();
        if (value == null || value.isBlank()) {
            errors.add("Cargo ref is required");
        } else if (value.length() > 10) {
            errors.add("Cargo ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLienFlag(CargoInvoiceDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVoyageRef(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag(CargoInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkCreatedTs(CargoInvoiceDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPerilCode(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkInsuredName(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTaxAmount(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkQuantity(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkReserveAmount2(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity2(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity3(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContainerCount2(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPerilCode2(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkCurrencyCode2(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPriority2(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkReserveAmount3(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkVoyageRef2(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag2(CargoInvoiceDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkLienFlag3(CargoInvoiceDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkContainerCount3(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVoyageRef3(CargoInvoiceDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkReserveAmount4(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTaxAmount2(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkCreatedTs2(CargoInvoiceDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkTaxAmount3(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkApprovedFlag2(CargoInvoiceDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkQuantity4(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkReserveAmount5(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount6(CargoInvoiceDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority3(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPriority4(CargoInvoiceDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

}
