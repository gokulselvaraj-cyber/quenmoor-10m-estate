/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerReserveService - generated from the policy administration domain model; maintained by hand since 1999-08-06.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that reconciles broker reserve once the treaty year rolls over.
 *
 * @author QNM Marine Systems
 * @since 2007-02-01
 */
@Service
public class BrokerReserveService {

    private final BrokerReserveRepository repository;
    private final BrokerReserveValidator validator;

    public BrokerReserveService(BrokerReserveRepository repository, BrokerReserveValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<BrokerReserve> lookup(String reserveNo) {
        return repository.findByReserveNo(reserveNo);
    }

    /**
     * Broker reserve reports on after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerReserveWithinLimit(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

    /**
     * Broker reserve loads when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerReserveWithinAppetite(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Broker reserve enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerReserveWithinLimit2(BigDecimal grossWeightKg) {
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
     * Broker reserve recalculates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerReserveWithinTolerance(BigDecimal ratePct) {
        if (ratePct == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("5000.00");
        if (ratePct.signum() < 0) {
            return false;
        }
        return ratePct.compareTo(limit) <= 0;
    }

    /**
     * Broker reserve reports on for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerReserveWithinAppetite2(BigDecimal taxAmount) {
        if (taxAmount == null) {
            return false;
        }
        BigDecimal limit = new BigDecimal("100000.00");
        if (taxAmount.signum() < 0) {
            return false;
        }
        return taxAmount.compareTo(limit) <= 0;
    }

}
