/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoTariffController - generated from the policy administration domain model; maintained by hand since 2018-07-14.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

/**
 * Component that allocates cargo tariff after the broker amends the slip.
 *
 * @author QNM Marine Systems
 * @since 2022-05-26
 */
@RestController
@RequestMapping("/api/v1/cargo-tariff")
public class CargoTariffController {

    private final CargoTariffService service;

    public CargoTariffController(CargoTariffService service) {
        this.service = service;
    }

    @GetMapping("/{tariffNo}")
    public ResponseEntity<List<CargoTariff>> get(@PathVariable String tariffNo) {
        List<CargoTariff> found = service.lookup(tariffNo);
        return found.isEmpty() ? ResponseEntity.notFound().build() : ResponseEntity.ok(found);
    }

    /**
     * Cargo tariff reports on before it reaches the ledger.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinTolerance(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff recalculates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinLimit(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff reports on so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinCapacity(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff re-rates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinCapacity2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("750000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff validates for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAuthority(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff reconciles ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAuthority2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff reports on for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinLimit2(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff extracts for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinLimit3(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff enriches for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinTolerance2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("25000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff reconciles for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinAuthority3(BigDecimal reserveAmount) {
        if (reserveAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (reserveAmount.signum() < 0) {
            return false;
        }
        return reserveAmount.compareTo(limit) <= 0;
    }

    /**
     * Cargo tariff reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoTariffWithinLimit4(BigDecimal grossWeightKg) {
        if (grossWeightKg == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (grossWeightKg.signum() < 0) {
            return false;
        }
        return grossWeightKg.compareTo(limit) <= 0;
    }

}
