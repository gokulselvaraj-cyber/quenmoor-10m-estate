// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-route - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacCargoRoute } from './apac-cargo-route.model';

export class ApacCargoRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacCargoRoute[]> {
    const { rows } = await this.pool.query<ApacCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_cargo_route WHERE gross_amount = $1 ORDER BY cargo_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacCargoRoute[]> {
    const { rows } = await this.pool.query<ApacCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_cargo_route WHERE approved_flag = $1 ORDER BY cargo_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacCargoRoute[]> {
    const { rows } = await this.pool.query<ApacCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", gross_amount AS "grossAmount", quantity AS "quantity" FROM qnm.apac_cargo_route WHERE priority = $1 ORDER BY cargo_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac cargo route validates for the monthly bordereau. */
export function isApacCargoRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route validates for sanction screening. */
export function isApacCargoRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route allocates for sanction screening. */
export function isApacCargoRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo route reconciles for the monthly bordereau. */
export function isApacCargoRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route reverses before it reaches the ledger. */
export function isApacCargoRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route flags so finance can reconcile. */
export function isApacCargoRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo route reconciles for the quarter-end accrual. */
export function isApacCargoRouteWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo route loads for sanction screening. */
export function isApacCargoRouteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

