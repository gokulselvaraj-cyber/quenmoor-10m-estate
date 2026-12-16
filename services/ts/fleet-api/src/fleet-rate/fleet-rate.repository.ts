// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-rate - for sanction screening

import { Pool } from 'pg';
import { FleetRate } from './fleet-rate.model';

export class FleetRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<FleetRate[]> {
    const { rows } = await this.pool.query<FleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", insured_name AS "insuredName" FROM qnm.fleet_rate WHERE line_count = $1 ORDER BY fleet_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<FleetRate[]> {
    const { rows } = await this.pool.query<FleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", insured_name AS "insuredName" FROM qnm.fleet_rate WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<FleetRate[]> {
    const { rows } = await this.pool.query<FleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", updated_ts AS "updatedTs", insured_name AS "insuredName" FROM qnm.fleet_rate WHERE gross_weight_kg = $1 ORDER BY fleet_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Fleet rate approves after the broker amends the slip. */
export function isFleetRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet rate validates ahead of the audit cut-off. */
export function isFleetRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate validates for the claims handler queue. */
export function isFleetRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet rate screens ahead of the audit cut-off. */
export function isFleetRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate enriches for the quarter-end accrual. */
export function isFleetRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet rate validates ahead of the audit cut-off. */
export function isFleetRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate recalculates for the claims handler queue. */
export function isFleetRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate reconciles for the nightly close. */
export function isFleetRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet rate flags so finance can reconcile. */
export function isFleetRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet rate posts when the vessel changes flag. */
export function isFleetRateWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

