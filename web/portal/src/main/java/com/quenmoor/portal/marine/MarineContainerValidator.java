/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * MarineContainerValidator - generated from the policy administration domain model; maintained by hand since 1994-07-18.
 */
package com.quenmoor.portal.marine;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates marine container when the vessel changes flag.
 *
 * @author QNM Marine Systems
 * @since 2010-07-07
 */
@Component
public class MarineContainerValidator {

    public List<String> validate(MarineContainerDto dto) {
        List<String> errors = new ArrayList<>();
        checkContainerNo(dto, errors);
        checkMarineRef(dto, errors);
        checkVoyageRef(dto, errors);
        checkApprovedFlag(dto, errors);
        checkPerilCode(dto, errors);
        checkReserveAmount(dto, errors);
        checkQuantity(dto, errors);
        checkGrossAmount(dto, errors);
        checkBrokerRef(dto, errors);
        checkContactEmail(dto, errors);
        return errors;
    }

    private void checkContainerNo(MarineContainerDto dto, List<String> errors) {
        String value = dto.getContainerNo();
        if (value == null || value.isBlank()) {
            errors.add("Container no is required");
        } else if (value.length() > 12) {
            errors.add("Container no must not exceed 12 characters");
        }
    }

    private void checkMarineRef(MarineContainerDto dto, List<String> errors) {
        String value = dto.getMarineRef();
        if (value == null || value.isBlank()) {
            errors.add("Marine ref is required");
        } else if (value.length() > 12) {
            errors.add("Marine ref must not exceed 12 characters");
        }
    }

    private void checkVoyageRef(MarineContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkApprovedFlag(MarineContainerDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkPerilCode(MarineContainerDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkReserveAmount(MarineContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getReserveAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Reserve amount must not be negative");
        }
    }

    private void checkQuantity(MarineContainerDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkGrossAmount(MarineContainerDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Gross amount must not be negative");
        }
    }

    private void checkBrokerRef(MarineContainerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkContactEmail(MarineContainerDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef2(MarineContainerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

}
