/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReserveValidator - generated from the policy administration domain model; maintained by hand since 2007-01-06.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that validates broker reserve when the surveyor report arrives.
 *
 * @author QNM Marine Systems
 * @since 2018-05-06
 */
@Component
public class BrokerReserveValidator {

    public List<String> validate(BrokerReserveDto dto) {
        List<String> errors = new ArrayList<>();
        checkReserveNo(dto, errors);
        checkBrokerRef(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkVoyageRef(dto, errors);
        checkPerilCode(dto, errors);
        checkTaxAmount(dto, errors);
        checkRatePct(dto, errors);
        checkTreatyRef(dto, errors);
        checkCancelledFlag(dto, errors);
        checkSettlementDate(dto, errors);
        checkQuantity(dto, errors);
        checkContactEmail(dto, errors);
        checkVesselName(dto, errors);
        return errors;
    }

    private void checkReserveNo(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkBrokerRef(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 10) {
            errors.add("Broker ref must not exceed 10 characters");
        }
    }

    private void checkGrossWeightKg(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkVoyageRef(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkPerilCode(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkTaxAmount(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkRatePct(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTreatyRef(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCancelledFlag(BrokerReserveDto dto, List<String> errors) {
        // cancelled flag needs no validation
    }

    private void checkSettlementDate(BrokerReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2012, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkQuantity(BrokerReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVesselName(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTreatyRef2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkGrossWeightKg2(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkTaxAmount2(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkTaxAmount3(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getTaxAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Tax amount must not be negative");
        }
    }

    private void checkQuantity2(BrokerReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkVesselName2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkTreatyRef3(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkVesselName3(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkContactEmail2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkReserveNo2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkVesselName4(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkReserveNo3(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getReserveNo();
        if (value == null || value.isBlank()) {
            errors.add("Reserve no is required");
        } else if (value.length() > 12) {
            errors.add("Reserve no must not exceed 12 characters");
        }
    }

    private void checkPerilCode2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getPerilCode();
        if (value == null || value.isBlank()) {
            errors.add("Peril code is required");
        } else if (value.length() > 4) {
            errors.add("Peril code must not exceed 4 characters");
        }
    }

    private void checkSettlementDate2(BrokerReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2002, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkQuantity3(BrokerReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkSettlementDate3(BrokerReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkQuantity4(BrokerReserveDto dto, List<String> errors) {
        if (dto.getQuantity() < 0) {
            errors.add("Quantity must not be negative");
        }
    }

    private void checkContactEmail3(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getContactEmail();
        if (value == null || value.isBlank()) {
            errors.add("Contact email is required");
        } else if (value.length() > 80) {
            errors.add("Contact email must not exceed 80 characters");
        }
    }

    private void checkVoyageRef2(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkSettlementDate4(BrokerReserveDto dto, List<String> errors) {
        LocalDate value = dto.getSettlementDate();
        if (value != null && value.isBefore(LocalDate.of(2011, 1, 1))) {
            errors.add("Settlement date is before the system start date");
        }
    }

    private void checkGrossWeightKg3(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct2(BrokerReserveDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkVesselName5(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkVesselName6(BrokerReserveDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
