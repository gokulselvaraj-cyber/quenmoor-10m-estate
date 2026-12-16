/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerJournalValidator - generated from the policy administration domain model; maintained by hand since 1994-12-09.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives broker journal after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2017-06-19
 */
@Component
public class BrokerJournalValidator {

    public List<String> validate(BrokerJournalDto dto) {
        List<String> errors = new ArrayList<>();
        checkJournalNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkTreatyRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkLienFlag(dto, errors);
        checkReserveAmount(dto, errors);
        checkCurrencyCode(dto, errors);
        checkContainerCount(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkJournalNo(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkInsuredName(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkTreatyRef(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkLienFlag(BrokerJournalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkReserveAmount(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkCurrencyCode(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount(BrokerJournalDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCancelledFlag(BrokerJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag2(BrokerJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCancelledFlag3(BrokerJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkJournalNo2(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg3(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkReserveAmount2(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkLienFlag2(BrokerJournalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCurrencyCode2(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkContainerCount2(BrokerJournalDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkCurrencyCode3(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLienFlag3(BrokerJournalDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCancelledFlag4(BrokerJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkGrossWeightKg4(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTreatyRef2(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkInsuredName2(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkBrokerRef2(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode4(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef3(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkReserveAmount3(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkTreatyRef3(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkJournalNo3(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef4(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg5(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCancelledFlag5(BrokerJournalDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName3(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkJournalNo4(BrokerJournalDto dto, List<String> errors) {
        String value = dto.getJournalNo();
        if (value == null || value.isBlank()) {
            errors.add("Journal no is required");
        } else if (value.length() > 12) {
            errors.add("Journal no must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg6(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg7(BrokerJournalDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

}
