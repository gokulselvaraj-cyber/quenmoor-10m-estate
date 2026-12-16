// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-route - for the nightly close

import { Pool } from 'pg';
import { HullRoute } from './hull-route.model';

export class HullRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<HullRoute[]> {
    const { rows } = await this.pool.query<HullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.hull_route WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<HullRoute[]> {
    const { rows } = await this.pool.query<HullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.hull_route WHERE priority = $1 ORDER BY hull_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<HullRoute[]> {
    const { rows } = await this.pool.query<HullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.hull_route WHERE currency_code = $1 ORDER BY hull_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Hull route reverses for the nightly close. */
export function isHullRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull route posts once the treaty year rolls over. */
export function isHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route loads for the nightly close. */
export function isHullRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route reconciles for sanction screening. */
export function isHullRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route enriches when the surveyor report arrives. */
export function isHullRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route reconciles after the broker amends the slip. */
export function isHullRouteWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route loads when the surveyor report arrives. */
export function isHullRouteWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull route validates ahead of the audit cut-off. */
export function isHullRouteWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull route allocates ahead of the audit cut-off. */
export function isHullRouteWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

