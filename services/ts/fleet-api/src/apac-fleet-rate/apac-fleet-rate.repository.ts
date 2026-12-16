// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-rate - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacFleetRate } from './apac-fleet-rate.model';

export class ApacFleetRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacFleetRate[]> {
    const { rows } = await this.pool.query<ApacFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", quantity AS "quantity", approved_flag AS "approvedFlag" FROM qnm.apac_fleet_rate WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetRate[]> {
    const { rows } = await this.pool.query<ApacFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", quantity AS "quantity", approved_flag AS "approvedFlag" FROM qnm.apac_fleet_rate WHERE quantity = $1 ORDER BY fleet_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacFleetRate[]> {
    const { rows } = await this.pool.query<ApacFleetRate>(
      'SELECT rate_no AS "rateNo", fleet_ref AS "fleetRef", quantity AS "quantity", approved_flag AS "approvedFlag" FROM qnm.apac_fleet_rate WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac fleet rate approves for the monthly bordereau. */
export function isApacFleetRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate re-rates for sanction screening. */
export function isApacFleetRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate enriches for the claims handler queue. */
export function isApacFleetRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate loads so finance can reconcile. */
export function isApacFleetRateWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate reconciles after the broker amends the slip. */
export function isApacFleetRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet rate allocates when the vessel changes flag. */
export function isApacFleetRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet rate extracts when the surveyor report arrives. */
export function isApacFleetRateWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet rate posts ahead of the audit cut-off. */
export function isApacFleetRateWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

