/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerTariffValidator - generated from the policy administration domain model; maintained by hand since 2005-11-21.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that screens broker tariff ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 2022-09-19
 */
@Component
public class BrokerTariffValidator {

    public List<String> validate(BrokerTariffDto dto) {
        List<String> errors = new ArrayList<>();
        checkTariffNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkReserveAmount(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkContainerCount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedTs(dto, errors);
        checkCargoClass(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkTariffNo(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount(BrokerTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity(BrokerTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkContainerCount(BrokerTariffDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfDischarge(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(BrokerTariffDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCargoClass(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPriority(BrokerTariffDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkContactEmail2(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkCargoClass2(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkContactEmail3(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkQuantity2(BrokerTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkQuantity3(BrokerTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkTariffNo2(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkTariffNo3(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount2(BrokerTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCargoClass4(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkBrokerRef2(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef3(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkCargoClass5(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass6(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCreatedTs2(BrokerTariffDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount3(BrokerTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPortOfDischarge2(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs3(BrokerTariffDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkReserveAmount4(BrokerTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity4(BrokerTariffDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority2(BrokerTariffDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPortOfDischarge3(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkTariffNo4(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkTariffNo5(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getTariffNo();
        if (value == null || value.isBlank()) {
            errors.add("Tariff no is required");
        } else if (value.length() > 12) {
            errors.add("Tariff no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount5(BrokerTariffDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkContainerCount2(BrokerTariffDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCreatedTs4(BrokerTariffDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkPortOfDischarge4(BrokerTariffDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

}
