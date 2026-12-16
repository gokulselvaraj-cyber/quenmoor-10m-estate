// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-depot - for sanction screening

import { Pool } from 'pg';
import { ApacFleetDepot } from './apac-fleet-depot.model';

export class ApacFleetDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacFleetDepot[]> {
    const { rows } = await this.pool.query<ApacFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", settlement_date AS "settlementDate" FROM qnm.apac_fleet_depot WHERE status_code = $1 ORDER BY fleet_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ApacFleetDepot[]> {
    const { rows } = await this.pool.query<ApacFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", settlement_date AS "settlementDate" FROM qnm.apac_fleet_depot WHERE settlement_date = $1 ORDER BY fleet_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByDepotNo(depotNo: string): Promise<ApacFleetDepot[]> {
    const { rows } = await this.pool.query<ApacFleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", peril_code AS "perilCode", settlement_date AS "settlementDate" FROM qnm.apac_fleet_depot WHERE depot_no = $1 ORDER BY fleet_ref LIMIT 100',
      [depotNo],
    );
    return rows;
  }

}

/** Apac fleet depot re-rates ahead of the audit cut-off. */
export function isApacFleetDepotWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot flags for the quarter-end accrual. */
export function isApacFleetDepotWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet depot re-rates for the nightly close. */
export function isApacFleetDepotWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet depot reports on once the treaty year rolls over. */
export function isApacFleetDepotWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot flags for the claims handler queue. */
export function isApacFleetDepotWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet depot extracts ahead of the audit cut-off. */
export function isApacFleetDepotWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot posts after the broker amends the slip. */
export function isApacFleetDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet depot screens once the treaty year rolls over. */
export function isApacFleetDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot allocates when the surveyor report arrives. */
export function isApacFleetDepotWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet depot flags once the treaty year rolls over. */
export function isApacFleetDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

