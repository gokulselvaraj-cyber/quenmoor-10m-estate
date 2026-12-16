/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerLineslipValidator - generated from the policy administration domain model; maintained by hand since 1998-04-18.
 */
package com.quenmoor.claims.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches broker lineslip for sanction screening.
 *
 * @author QNM Marine Systems
 * @since 2013-03-17
 */
@Component
public class BrokerLineslipValidator {

    public List<String> validate(BrokerLineslipDto dto) {
        List<String> errors = new ArrayList<>();
        checkLineslipNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkCountryCode(dto, errors);
        checkContainerCount(dto, errors);
        checkQuantity(dto, errors);
        checkCurrencyCode(dto, errors);
        checkCreatedBy(dto, errors);
        checkCancelledFlag(dto, errors);
        checkInsuredName(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkGrossWeightKg(dto, errors);
        return errors;
    }

    private void checkLineslipNo(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkUpdatedTs(BrokerLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkCountryCode(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkContainerCount(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkQuantity(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCurrencyCode(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getCurrencyCode();
        if (value == null || value.isBlank()) {
            errors.add("Currency code is required");
        } else if (value.length() > 3) {
            errors.add("Currency code must not exceed 3 characters");
        }
    }

    private void checkCreatedBy(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(BrokerLineslipDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkInsuredName(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkPortOfDischarge(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkGrossWeightKg(BrokerLineslipDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkQuantity2(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkBrokerRef2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs2(BrokerLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkLineslipNo2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getLineslipNo();
        if (value == null || value.isBlank()) {
            errors.add("Lineslip no is required");
        } else if (value.length() > 12) {
            errors.add("Lineslip no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef3(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkBrokerRef4(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkCountryCode2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkVoyageRef2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkContainerCount2(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkPortOfDischarge2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkQuantity3(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkBrokerRef5(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 12) {
            errors.add("Broker ref must not exceed 12 characters");
        }
    }

    private void checkContainerCount3(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkUpdatedTs3(BrokerLineslipDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkContainerCount4(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkInsuredName2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkCancelledFlag2(BrokerLineslipDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkQuantity4(BrokerLineslipDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedBy2(BrokerLineslipDto dto, List<String> errors) {
        String value = dto.getCreatedBy();
        if (value == null || value.isBlank()) {
            errors.add("Created by is required");
        } else if (value.length() > 12) {
            errors.add("Created by must not exceed 12 characters");
        }
    }

}
