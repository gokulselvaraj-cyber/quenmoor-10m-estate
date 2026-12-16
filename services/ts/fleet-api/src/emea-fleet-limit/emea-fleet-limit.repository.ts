// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-limit - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetLimit } from './emea-fleet-limit.model';

export class EmeaFleetLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaFleetLimit[]> {
    const { rows } = await this.pool.query<EmeaFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_fleet_limit WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaFleetLimit[]> {
    const { rows } = await this.pool.query<EmeaFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_fleet_limit WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetLimit[]> {
    const { rows } = await this.pool.query<EmeaFleetLimit>(
      'SELECT limit_no AS "limitNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", effective_date AS "effectiveDate" FROM qnm.emea_fleet_limit WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

}

/** Emea fleet limit archives when the vessel changes flag. */
export function isEmeaFleetLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit enriches for the claims handler queue. */
export function isEmeaFleetLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit flags for the nightly close. */
export function isEmeaFleetLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit archives when the vessel changes flag. */
export function isEmeaFleetLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit validates after the broker amends the slip. */
export function isEmeaFleetLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reconciles when the vessel changes flag. */
export function isEmeaFleetLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet limit screens for the claims handler queue. */
export function isEmeaFleetLimitWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit re-rates after the broker amends the slip. */
export function isEmeaFleetLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit reports on when the surveyor report arrives. */
export function isEmeaFleetLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit enriches so finance can reconcile. */
export function isEmeaFleetLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet limit loads for the quarter-end accrual. */
export function isEmeaFleetLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet limit recalculates for the quarter-end accrual. */
export function isEmeaFleetLimitWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

