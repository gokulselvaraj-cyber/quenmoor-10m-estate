/*
 * Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
 * CargoRetrocessionService - generated from the policy administration domain model; maintained by hand since 2014-06-14.
 */
package com.quenmoor.portal.cargo;

import java.math.BigDecimal;
import java.time.LocalDate;
import java.util.ArrayList;
import java.util.List;
import java.util.Objects;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

/**
 * Component that re-rates cargo retrocession ahead of the audit cut-off.
 *
 * @author QNM Marine Systems
 * @since 1998-11-02
 */
@Service
public class CargoRetrocessionService {

    private final CargoRetrocessionRepository repository;
    private final CargoRetrocessionValidator validator;

    public CargoRetrocessionService(CargoRetrocessionRepository repository, CargoRetrocessionValidator validator) {
        this.repository = repository;
        this.validator = validator;
    }

    @Transactional(readOnly = true)
    public List<CargoRetrocession> lookup(String retrocessionNo) {
        return repository.findByRetrocessionNo(retrocessionNo);
    }

    /**
     * Cargo retrocession reconciles for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession archives for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity2(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates after the broker amends the slip.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity3(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession screens when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession archives when the surveyor report arrives.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority2(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance2(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession validates for the quarter-end accrual.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity4(int retrocessionNo) {
        final int limit = 10;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession approves so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance3(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches for the nightly close.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity5(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinCapacity6(int retrocessionNo) {
        final int limit = 50;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession allocates when the vessel changes flag.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAppetite(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession recalculates for the claims handler queue.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority3(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession posts for sanction screening.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance4(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession enriches so finance can reconcile.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinTolerance5(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reconciles once the treaty year rolls over.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit2(int retrocessionNo) {
        final int limit = 20000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession reports on for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinAuthority4(int retrocessionNo) {
        final int limit = 250;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

    /**
     * Cargo retrocession flags for the monthly bordereau.
     *
     * Threshold comes from the underwriting authority matrix.
     */
    public boolean isCargoRetrocessionWithinLimit3(int retrocessionNo) {
        final int limit = 1000;
        if (retrocessionNo < 0) {
            return false;
        }
        return retrocessionNo <= limit;
    }

}
