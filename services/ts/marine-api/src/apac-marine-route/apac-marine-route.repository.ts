// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-route - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacMarineRoute } from './apac-marine-route.model';

export class ApacMarineRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacMarineRoute[]> {
    const { rows } = await this.pool.query<ApacMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.apac_marine_route WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<ApacMarineRoute[]> {
    const { rows } = await this.pool.query<ApacMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.apac_marine_route WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacMarineRoute[]> {
    const { rows } = await this.pool.query<ApacMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", line_count AS "lineCount" FROM qnm.apac_marine_route WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac marine route posts once the treaty year rolls over. */
export function isApacMarineRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine route reconciles ahead of the audit cut-off. */
export function isApacMarineRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route reverses before it reaches the ledger. */
export function isApacMarineRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine route reverses when the vessel changes flag. */
export function isApacMarineRouteWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route allocates after the broker amends the slip. */
export function isApacMarineRouteWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route flags for the quarter-end accrual. */
export function isApacMarineRouteWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine route enriches for the claims handler queue. */
export function isApacMarineRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route reconciles when the vessel changes flag. */
export function isApacMarineRouteWithinAuthority6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine route loads when the surveyor report arrives. */
export function isApacMarineRouteWithinAuthority7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine route enriches once the treaty year rolls over. */
export function isApacMarineRouteWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

