/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * InlandShipmentValidator - generated from the policy administration domain model; maintained by hand since 2017-09-27.
 */
package com.quenmoor.portal.inland;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads inland shipment for the monthly bordereau.
 *
 * @author QNM Marine Systems
 * @since 2015-10-20
 */
@Component
public class InlandShipmentValidator {

    public List<String> validate(InlandShipmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkShipmentNo(dto, errors);
        checkInlandRef(dto, errors);
        checkLienFlag(dto, errors);
        checkPriority(dto, errors);
        checkBrokerRef(dto, errors);
        checkCargoClass(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkCreatedTs(dto, errors);
        checkQuantity(dto, errors);
        checkCancelledFlag(dto, errors);
        checkCountryCode(dto, errors);
        return errors;
    }

    private void checkShipmentNo(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkInlandRef(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkLienFlag(InlandShipmentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkPriority(InlandShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkBrokerRef(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkCargoClass(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkPortOfDischarge(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCreatedTs(InlandShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkQuantity(InlandShipmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCancelledFlag(InlandShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCountryCode(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkCreatedTs2(InlandShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCreatedTs3(InlandShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag2(InlandShipmentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkQuantity2(InlandShipmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkPriority2(InlandShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkShipmentNo2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkQuantity3(InlandShipmentDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkCreatedTs4(InlandShipmentDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkCountryCode2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getCountryCode();
        if (value == null || value.isBlank()) {
            errors.add("Country code is required");
        } else if (value.length() > 2) {
            errors.add("Country code must not exceed 2 characters");
        }
    }

    private void checkBrokerRef2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkPortOfDischarge3(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkLienFlag3(InlandShipmentDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkCancelledFlag2(InlandShipmentDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkCargoClass2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkInlandRef2(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getInlandRef();
        if (value == null || value.isBlank()) {
            errors.add("Inland ref is required");
        } else if (value.length() > 10) {
            errors.add("Inland ref must not exceed 10 characters");
        }
    }

    private void checkShipmentNo3(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(InlandShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

}
