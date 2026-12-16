/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerWarrantyValidator - generated from the policy administration domain model; maintained by hand since 2007-10-16.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that archives broker warranty ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1997-05-21
 */
@Component
public class BrokerWarrantyValidator {

    public List<String> validate(BrokerWarrantyDto dto) {
        List<String> errors = new ArrayList<>();
        checkWarrantyNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkInsuredName(dto, errors);
        checkContainerCount(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        checkPortOfDischarge(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkCancelledFlag(dto, errors);
        checkContactEmail(dto, errors);
        checkApprovedFlag(dto, errors);
        checkVoyageRef(dto, errors);
        return errors;
    }

    private void checkWarrantyNo(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getWarrantyNo();
        if (value == null || value.isBlank()) {
            errors.add("Warranty no is required");
        } else if (value.length() > 12) {
            errors.add("Warranty no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkInsuredName(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getInsuredName();
        if (value == null || value.isBlank()) {
            errors.add("Insured name is required");
        } else if (value.length() > 60) {
            errors.add("Insured name must not exceed 60 characters");
        }
    }

    private void checkContainerCount(BrokerWarrantyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkVesselName(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(BrokerWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkPortOfDischarge(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkDeductibleAmount(BrokerWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkCancelledFlag(BrokerWarrantyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkContactEmail(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkApprovedFlag(BrokerWarrantyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

    private void checkVoyageRef(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkDeductibleAmount2(BrokerWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkBrokerRef2(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkContactEmail2(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName2(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContainerCount2(BrokerWarrantyDto dto, List<String> errors) {
        if (dto.getContainerCount() < 0) {
            errors.add("Container count must not be negative");
        }
    }

    private void checkContactEmail3(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkWarrantyNo2(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getWarrantyNo();
        if (value == null || value.isBlank()) {
            errors.add("Warranty no is required");
        } else if (value.length() > 12) {
            errors.add("Warranty no must not exceed 12 characters");
        }
    }

    private void checkPortOfDischarge2(BrokerWarrantyDto dto, List<String> errors) {
        String value = dto.getPortOfDischarge();
        if (value == null || value.isBlank()) {
            errors.add("Port of discharge is required");
        } else if (value.length() > 5) {
            errors.add("Port of discharge must not exceed 5 characters");
        }
    }

    private void checkCancelledFlag2(BrokerWarrantyDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkDeductibleAmount3(BrokerWarrantyDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkApprovedFlag2(BrokerWarrantyDto dto, List<String> errors) {
        // approved flag needs no validation
    }

}
