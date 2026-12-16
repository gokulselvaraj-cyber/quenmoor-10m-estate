/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineCarrierValidator - generated from the policy administration domain model; maintained by hand since 2023-02-17.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates marine carrier for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2007-02-23
 */
@Component
public class MarineCarrierValidator {

    public List<String> validate(MarineCarrierDto dto) {
        List<String> errors = new ArrayList<>();
        checkCarrierNo(dto, errors);
        checkMarineRef(dto, errors);
        checkCurrencyCode(dto, errors);
        checkPriority(dto, errors);
        checkLineCount(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCountryCode(dto, errors);
        checkPortOfLoading(dto, errors);
        checkUpdatedTs(dto, errors);
        checkInsuredName(dto, errors);
        checkSettlementDate(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkBrokerRef(dto, errors);
        checkCancelledFlag(dto, errors);
        return errors;
    }

    private void checkCarrierNo(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkCurrencyCode(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkPriority(MarineCarrierDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkLineCount(MarineCarrierDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkPortOfDischarge(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCountryCode(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPortOfLoading(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkUpdatedTs(MarineCarrierDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkInsuredName(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkSettlementDate(MarineCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2008, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossWeightKg(MarineCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkBrokerRef(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCancelledFlag(MarineCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkMarineRef2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkBrokerRef2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCancelledFlag2(MarineCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkPortOfLoading2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkSettlementDate2(MarineCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1993, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkUpdatedTs2(MarineCarrierDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkUpdatedTs3(MarineCarrierDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkMarineRef3(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkCancelledFlag3(MarineCarrierDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkUpdatedTs4(MarineCarrierDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPortOfLoading3(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getPortOfLoading();
        if (value == null || value.isBlank()) {
            errors.add("Port of loading is required");
        } else if (value.length() > 5) {
            errors.add("Port of loading must not exceed 5 characters");
        }
    }

    private void checkMarineRef4(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg2(MarineCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkPriority2(MarineCarrierDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef3(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfDischarge2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg3(MarineCarrierDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkCountryCode2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkPriority3(MarineCarrierDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCurrencyCode2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCurrencyCode3(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkLineCount2(MarineCarrierDto dto, List<String> errors) {
        if (dto.getLineCount() < 0) {
            errors.add("Line count must not be negative");
        }
    }

    private void checkCurrencyCode4(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkBrokerRef4(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkUpdatedTs5(MarineCarrierDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkPriority4(MarineCarrierDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkCarrierNo2(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getCarrierNo();
        if (value == null || value.isBlank()) {
            errors.add("Carrier no is required");
        } else if (value.length() > 12) {
            errors.add("Carrier no must not exceed 12 characters");
        }
    }

    private void checkMarineRef5(MarineCarrierDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 10) {
            errors.add("Marine ref must not exceed 10 characters");
        }
    }

    private void checkSettlementDate3(MarineCarrierDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2010, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

}
