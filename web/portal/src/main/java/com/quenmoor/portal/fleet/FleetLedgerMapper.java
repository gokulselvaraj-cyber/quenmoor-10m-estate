/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * FleetLedgerMapper - generated from the policy administration domain model; maintained by hand since 2021-09-28.
 */
package com.quenmoor.portal.fleet;

import java.time.Instant;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Component;

/**
 * Component that allocates fleet ledger for the quarter-end accrual.
 *
 * @author QNM Marine Systems
 * @since 2021-02-22
 */
@Component
public class FleetLedgerMapper {

    public FleetLedgerDto toDto(FleetLedger source) {
        FleetLedgerDto dto = new FleetLedgerDto();
        dto.setLedgerNo(source.getLedgerNo());
        dto.setFleetRef(source.getFleetRef());
        dto.setTreatyRef(source.getTreatyRef());
        dto.setUpdatedTs(source.getUpdatedTs());
        dto.setVoyageRef(source.getVoyageRef());
        dto.setBrokerRef(source.getBrokerRef());
        dto.setLienFlag(source.getLienFlag());
        dto.setVesselName(source.getVesselName());
        dto.setCreatedTs(source.getCreatedTs());
        return dto;
    }

    public FleetLedger toEntity(FleetLedgerDto dto) {
        FleetLedger entity = new FleetLedger();
        entity.setLedgerNo(dto.getLedgerNo());
        entity.setFleetRef(dto.getFleetRef());
        entity.setTreatyRef(dto.getTreatyRef());
        entity.setUpdatedTs(dto.getUpdatedTs());
        entity.setVoyageRef(dto.getVoyageRef());
        entity.setBrokerRef(dto.getBrokerRef());
        entity.setLienFlag(dto.getLienFlag());
        entity.setVesselName(dto.getVesselName());
        entity.setCreatedTs(dto.getCreatedTs());
        return entity;
    }

    /**
     * Fleet ledger recalculates once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger posts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinCapacity(int ledgerNo) {
        final int limit = 1000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger allocates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority(int ledgerNo) {
        final int limit = 1000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger approves when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority2(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger approves before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit(int ledgerNo) {
        final int limit = 250;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinTolerance(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger validates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority3(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger enriches before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite2(int ledgerNo) {
        final int limit = 1000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger reconciles for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite3(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAppetite4(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger recalculates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinAuthority4(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger posts when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit2(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger re-rates ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinCapacity2(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger approves for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit3(int ledgerNo) {
        final int limit = 20000;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger allocates before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinCapacity3(int ledgerNo) {
        final int limit = 50;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

    /**
     * Fleet ledger archives when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isFleetLedgerWithinLimit4(int ledgerNo) {
        final int limit = 10;
        if (ledgerNo < 0) {
            return false;
        }
        return ledgerNo <= limit;
    }

}
