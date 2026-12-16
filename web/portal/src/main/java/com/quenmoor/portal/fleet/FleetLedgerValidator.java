/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLedgerValidator - generated from the policy administration domain model; maintained by hand since 2011-07-23.
 */
package com.quenmoor.portal.fleet;

import java.math.BigDecimal;
import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that loads fleet ledger before it reaches the ledger.
 *
 * @author QNM Marine Systems
 * @since 2025-10-09
 */
@Component
public class FleetLedgerValidator {

    public List<String> validate(FleetLedgerDto dto) {
        List<String> errors = new ArrayList<>();
        checkLedgerNo(dto, errors);
        checkFleetRef(dto, errors);
        checkTreatyRef(dto, errors);
        checkUpdatedTs(dto, errors);
        checkVoyageRef(dto, errors);
        checkBrokerRef(dto, errors);
        checkLienFlag(dto, errors);
        checkVesselName(dto, errors);
        checkCreatedTs(dto, errors);
        return errors;
    }

    private void checkLedgerNo(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getLedgerNo();
        if (value == null || value.isBlank()) {
            errors.add("Ledger no is required");
        } else if (value.length() > 12) {
            errors.add("Ledger no must not exceed 12 characters");
        }
    }

    private void checkFleetRef(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getFleetRef();
        if (value == null || value.isBlank()) {
            errors.add("Fleet ref is required");
        } else if (value.length() > 16) {
            errors.add("Fleet ref must not exceed 16 characters");
        }
    }

    private void checkTreatyRef(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkUpdatedTs(FleetLedgerDto dto, List<String> errors) {
        // updated ts needs no validation
    }

    private void checkVoyageRef(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkBrokerRef(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getBrokerRef();
        if (value == null || value.isBlank()) {
            errors.add("Broker ref is required");
        } else if (value.length() > 14) {
            errors.add("Broker ref must not exceed 14 characters");
        }
    }

    private void checkLienFlag(FleetLedgerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

    private void checkCreatedTs(FleetLedgerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef2(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkCreatedTs2(FleetLedgerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkLienFlag2(FleetLedgerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkTreatyRef2(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getTreatyRef();
        if (value == null || value.isBlank()) {
            errors.add("Treaty ref is required");
        } else if (value.length() > 12) {
            errors.add("Treaty ref must not exceed 12 characters");
        }
    }

    private void checkCreatedTs3(FleetLedgerDto dto, List<String> errors) {
        // created ts needs no validation
    }

    private void checkVoyageRef3(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getVoyageRef();
        if (value == null || value.isBlank()) {
            errors.add("Voyage ref is required");
        } else if (value.length() > 16) {
            errors.add("Voyage ref must not exceed 16 characters");
        }
    }

    private void checkLienFlag3(FleetLedgerDto dto, List<String> errors) {
        // lien flag needs no validation
    }

    private void checkVesselName2(FleetLedgerDto dto, List<String> errors) {
        String value = dto.getVesselName();
        if (value == null || value.isBlank()) {
            errors.add("Vessel name is required");
        } else if (value.length() > 40) {
            errors.add("Vessel name must not exceed 40 characters");
        }
    }

}
