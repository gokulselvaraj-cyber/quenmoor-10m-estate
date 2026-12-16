// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-reserve - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetReserve } from './apac-fleet-reserve.model';

export class ApacFleetReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacFleetReserve[]> {
    const { rows } = await this.pool.query<ApacFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.apac_fleet_reserve WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacFleetReserve[]> {
    const { rows } = await this.pool.query<ApacFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.apac_fleet_reserve WHERE priority = $1 ORDER BY fleet_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacFleetReserve[]> {
    const { rows } = await this.pool.query<ApacFleetReserve>(
      'SELECT reserve_no AS "reserveNo", fleet_ref AS "fleetRef", priority AS "priority", updated_ts AS "updatedTs" FROM qnm.apac_fleet_reserve WHERE peril_code = $1 ORDER BY fleet_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

}

/** Apac fleet reserve validates for the quarter-end accrual. */
export function isApacFleetReserveWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve reports on for the claims handler queue. */
export function isApacFleetReserveWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve recalculates when the vessel changes flag. */
export function isApacFleetReserveWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve enriches for sanction screening. */
export function isApacFleetReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve reports on after the broker amends the slip. */
export function isApacFleetReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve enriches for the quarter-end accrual. */
export function isApacFleetReserveWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates after the broker amends the slip. */
export function isApacFleetReserveWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet reserve re-rates for sanction screening. */
export function isApacFleetReserveWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

