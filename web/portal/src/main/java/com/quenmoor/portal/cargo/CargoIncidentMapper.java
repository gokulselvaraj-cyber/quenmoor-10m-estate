/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoIncidentMapper - generated from the policy administration domain model; maintained by hand since 2016-11-22.
 */
package com.quenmoor.portal.cargo;

import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that posts cargo incident after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2016-08-09
 */
@Component
public class CargoIncidentMapper {

    public CargoIncidentDto toDto(CargoIncident source) {
        CargoIncidentDto dto = new CargoIncidentDto();
        dto.setIncidentNo(source.getIncidentNo());
        dto.setCargoRef(source.getCargoRef());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setApprovedFlag(source.getApprovedFlag());
        dto.setContactEmail(source.getContactEmail());
        dto.setInsuredName(source.getInsuredName());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setCreatedBy(source.getCreatedBy());
        return dto;
    }

    public CargoIncident toEntity(CargoIncidentDto dto) {
        CargoIncident entity = new CargoIncident();
        entity.setIncidentNo(dto.getIncidentNo());
        entity.setCargoRef(dto.getCargoRef());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setApprovedFlag(dto.getApprovedFlag());
        entity.setContactEmail(dto.getContactEmail());
        entity.setInsuredName(dto.getInsuredName());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setCreatedBy(dto.getCreatedBy());
        return entity;
    }

    /**
     * Cargo incident approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reverses ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinTolerance(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident validates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit2(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reports on when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit3(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident re-rates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit4(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident archives ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit5(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident posts once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAuthority2(int incidentNo) {
        final int limit = 250;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident allocates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite(int incidentNo) {
        final int limit = 50;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinLimit6(int incidentNo) {
        final int limit = 20000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

    /**
     * Cargo incident approves once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoIncidentWithinAppetite2(int incidentNo) {
        final int limit = 1000;
        if (incidentNo < 0) {
            return false;
        }
        return incidentNo <= limit;
    }

}
