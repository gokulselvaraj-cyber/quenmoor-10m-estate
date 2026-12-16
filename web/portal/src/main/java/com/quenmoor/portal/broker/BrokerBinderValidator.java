/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerBinderValidator - generated from the policy administration domain model; maintained by hand since 2010-05-24.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that reverses broker binder before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 1996-07-25
 */
@Component
public class BrokerBinderValidator {

    public List<String> validate(BrokerBinderDto dto) {
        List<String> errors = new ArrayList<>();
        checkBinderNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkReserveAmount(dto, errors);
        checkTaxAmount(dto, errors);
        checkLineCount(dto, errors);
        checkVesselName(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkUpdatedTs(dto, errors);
        checkPriority(dto, errors);
        return errors;
    }

    private void checkBinderNo(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTaxAmount(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount(BrokerBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkVesselName(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkDeductibleAmount(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkUpdatedTs(BrokerBinderDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority(BrokerBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTaxAmount2(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkBinderNo2(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkTaxAmount3(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkVesselName2(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkReserveAmount2(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkPriority2(BrokerBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkPriority3(BrokerBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkTaxAmount4(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkBinderNo3(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkReserveAmount3(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkBrokerRef2(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkReserveAmount4(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkReserveAmount5(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkDeductibleAmount2(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkTaxAmount5(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkDeductibleAmount3(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBinderNo4(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode2(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBinderNo5(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(BrokerBinderDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority4(BrokerBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCurrencyCode3(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkReserveAmount6(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkBrokerRef3(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCurrencyCode4(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkUpdatedTs3(BrokerBinderDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkReserveAmount7(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLineCount2(BrokerBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkReserveAmount8(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkBrokerRef4(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkTaxAmount6(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkLineCount3(BrokerBinderDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkDeductibleAmount4(BrokerBinderDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPriority5(BrokerBinderDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBinderNo6(BrokerBinderDto dto, List<String> errors) {
        String value = dto.getBinderNo();
        if (value == null || value.isBlank()) {
            errors.add("Binder no is required");
        } else if (value.length() > 12) {
            errors.add("Binder no must not exceed 12 characters");
        }
    }

}
