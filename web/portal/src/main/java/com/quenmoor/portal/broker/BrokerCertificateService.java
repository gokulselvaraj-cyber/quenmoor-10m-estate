/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * BrokerCertificateService - generated from the policy administration domain model; maintained by hand since 2006-05-20.
 */
package com.quenmoor.portal.broker;

import java.math.BigDecimal;
import java.time.Instant;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that allocates broker certificate for the claims handler queue.
 *
 * @author QNM Marine Systems
 * @since 2009-01-25
 */
@Service
public class BrokerCertificateService {

    private final BrokerCertificateRepository repository;
    private final BrokerCertificateValidator validator;

    public BrokerCertificateService(BrokerCertificateRepository repository, BrokerCertificateValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<BrokerCertificate> lookup(String certificateNo) {
        return repository.findByCertificateNo(certificateNo);
    }

    /**
     * Broker certificate extracts for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinTolerance(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate validates for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAppetite(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate enriches when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinLimit(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate re-rates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinCapacity(int priority) {
        final int limit = 1000;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker certificate loads once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinLimit2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate re-rates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinLimit3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate validates when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAuthority(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate enriches ahead of the audit cut-off.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAuthority2(int priority) {
        final int limit = 50;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker certificate re-rates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinTolerance2(int containerCount) {
        final int limit = 20000;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate loads when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAppetite2(int priority) {
        final int limit = 250;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

    /**
     * Broker certificate approves after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAuthority3(int containerCount) {
        final int limit = 50;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate allocates for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinCapacity2(int containerCount) {
        final int limit = 250;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate archives for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAppetite3(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate enriches after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinAppetite4(int containerCount) {
        final int limit = 10;
        if (containerCount < 0) {
            return false;
        }
        return containerCount <= limit;
    }

    /**
     * Broker certificate re-rates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isBrokerCertificateWithinLimit4(int priority) {
        final int limit = 10;
        if (priority < 0) {
            return false;
        }
        return priority <= limit;
    }

}
