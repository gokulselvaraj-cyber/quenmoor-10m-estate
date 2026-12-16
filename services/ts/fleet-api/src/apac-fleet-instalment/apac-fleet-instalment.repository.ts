// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-instalment - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacFleetInstalment } from './apac-fleet-instalment.model';

export class ApacFleetInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<ApacFleetInstalment[]> {
    const { rows } = await this.pool.query<ApacFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_fleet_instalment WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacFleetInstalment[]> {
    const { rows } = await this.pool.query<ApacFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_fleet_instalment WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<ApacFleetInstalment[]> {
    const { rows } = await this.pool.query<ApacFleetInstalment>(
      'SELECT instalment_no AS "instalmentNo", fleet_ref AS "fleetRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.apac_fleet_instalment WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac fleet instalment extracts before it reaches the ledger. */
export function isApacFleetInstalmentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment extracts when the surveyor report arrives. */
export function isApacFleetInstalmentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment enriches when the surveyor report arrives. */
export function isApacFleetInstalmentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment allocates once the treaty year rolls over. */
export function isApacFleetInstalmentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment screens for sanction screening. */
export function isApacFleetInstalmentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment extracts when the vessel changes flag. */
export function isApacFleetInstalmentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet instalment recalculates after the broker amends the slip. */
export function isApacFleetInstalmentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

