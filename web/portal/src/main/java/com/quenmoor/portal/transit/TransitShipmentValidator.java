/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * TransitShipmentValidator - generated from the policy administration domain model; maintained by hand since 2011-01-13.
 */
package com.quenmoor.portal.transit;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that enriches transit shipment once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2003-02-01
 */
@Component
public class TransitShipmentValidator {

    public List<String> validate(TransitShipmentDto dto) {
        List<String> errors = new ArrayList<>();
        checkShipmentNo(dto, errors);
        checkTransitRef(dto, errors);
        checkVesselName(dto, errors);
        checkSumInsured(dto, errors);
        checkExpiryDate(dto, errors);
        checkRatePct(dto, errors);
        checkDeductibleAmount(dto, errors);
        checkPriority(dto, errors);
        checkGrossWeightKg(dto, errors);
        checkStatusCode(dto, errors);
        checkCargoClass(dto, errors);
        return errors;
    }

    private void checkShipmentNo(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkTransitRef(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkVesselName(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkSumInsured(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkExpiryDate(TransitShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1995, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkRatePct(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkDeductibleAmount(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkPriority(TransitShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkGrossWeightKg(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkStatusCode(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkCargoClass(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkCargoClass2(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkShipmentNo2(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkPriority2(TransitShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkExpiryDate2(TransitShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1996, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkStatusCode2(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg2(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg3(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkRatePct2(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getRatePct();
        if (value != null && value.signum() < 0) {
            errors.add("Rate pct must not be negative");
        }
    }

    private void checkTransitRef2(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkTransitRef3(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkStatusCode3(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkVesselName2(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkDeductibleAmount2(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getDeductibleAmount();
        if (value != null && value.signum() < 0) {
            errors.add("Deductible amount must not be negative");
        }
    }

    private void checkExpiryDate3(TransitShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1994, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTransitRef4(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkPriority3(TransitShipmentDto dto, List<String> errors) {
        if (dto.getPriority() < 0) {
            errors.add("Priority must not be negative");
        }
    }

    private void checkStatusCode4(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkExpiryDate4(TransitShipmentDto dto, List<String> errors) {
        LocalDate value = dto.getExpiryDate();
        if (value != null && value.isBefore(LocalDate.of(1997, 1, 1))) {
            errors.add("Expiry date is before the system start date");
        }
    }

    private void checkTransitRef5(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getTransitRef();
        if (value == null || value.isBlank()) {
            errors.add("Transit ref is required");
        } else if (value.length() > 16) {
            errors.add("Transit ref must not exceed 16 characters");
        }
    }

    private void checkSumInsured2(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getSumInsured();
        if (value != null && value.signum() < 0) {
            errors.add("Sum insured must not be negative");
        }
    }

    private void checkGrossWeightKg4(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkGrossWeightKg5(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkShipmentNo3(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkShipmentNo4(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkCargoClass3(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getCargoClass();
        if (value == null || value.isBlank()) {
            errors.add("Cargo class is required");
        } else if (value.length() > 4) {
            errors.add("Cargo class must not exceed 4 characters");
        }
    }

    private void checkStatusCode5(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getStatusCode();
        if (value == null || value.isBlank()) {
            errors.add("Status code is required");
        } else if (value.length() > 3) {
            errors.add("Status code must not exceed 3 characters");
        }
    }

    private void checkGrossWeightKg6(TransitShipmentDto dto, List<String> errors) {
        BigDecimal value = dto.getGrossWeightKg();
        if (value != null && value.signum() < 0) {
            errors.add("Gross weight kg must not be negative");
        }
    }

    private void checkShipmentNo5(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkShipmentNo6(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getShipmentNo();
        if (value == null || value.isBlank()) {
            errors.add("Shipment no is required");
        } else if (value.length() > 12) {
            errors.add("Shipment no must not exceed 12 characters");
        }
    }

    private void checkVesselName3(TransitShipmentDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
