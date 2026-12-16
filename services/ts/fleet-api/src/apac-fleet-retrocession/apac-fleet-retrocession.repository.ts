// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-retrocession - for sanction screening

import { Pool } from 'pg';
import { ApacFleetRetrocession } from './apac-fleet-retrocession.model';

export class ApacFleetRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByRetrocessionNo(retrocessionNo: string): Promise<ApacFleetRetrocession[]> {
    const { rows } = await this.pool.query<ApacFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.apac_fleet_retrocession WHERE retrocession_no = $1 ORDER BY fleet_ref LIMIT 100',
      [retrocessionNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacFleetRetrocession[]> {
    const { rows } = await this.pool.query<ApacFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.apac_fleet_retrocession WHERE net_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<ApacFleetRetrocession[]> {
    const { rows } = await this.pool.query<ApacFleetRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", fleet_ref AS "fleetRef", settlement_date AS "settlementDate", created_by AS "createdBy" FROM qnm.apac_fleet_retrocession WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Apac fleet retrocession extracts for the quarter-end accrual. */
export function isApacFleetRetrocessionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession extracts for the nightly close. */
export function isApacFleetRetrocessionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession allocates once the treaty year rolls over. */
export function isApacFleetRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession allocates for the quarter-end accrual. */
export function isApacFleetRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession extracts ahead of the audit cut-off. */
export function isApacFleetRetrocessionWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession reports on after the broker amends the slip. */
export function isApacFleetRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession reverses when the vessel changes flag. */
export function isApacFleetRetrocessionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession validates when the surveyor report arrives. */
export function isApacFleetRetrocessionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession re-rates for the claims handler queue. */
export function isApacFleetRetrocessionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet retrocession reconciles for sanction screening. */
export function isApacFleetRetrocessionWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

