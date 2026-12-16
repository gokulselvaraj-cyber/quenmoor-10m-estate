// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-route - for sanction screening

import { Pool } from 'pg';
import { ApacHullRoute } from './apac-hull-route.model';

export class ApacHullRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRouteNo(routeNo: string): Promise<ApacHullRoute[]> {
    const { rows } = await this.pool.query<ApacHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.apac_hull_route WHERE route_no = $1 ORDER BY hull_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<ApacHullRoute[]> {
    const { rows } = await this.pool.query<ApacHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.apac_hull_route WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacHullRoute[]> {
    const { rows } = await this.pool.query<ApacHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", country_code AS "countryCode", tax_amount AS "taxAmount" FROM qnm.apac_hull_route WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Apac hull route flags once the treaty year rolls over. */
export function isApacHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route posts before it reaches the ledger. */
export function isApacHullRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route re-rates for the monthly bordereau. */
export function isApacHullRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route enriches ahead of the audit cut-off. */
export function isApacHullRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route reverses for the claims handler queue. */
export function isApacHullRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route enriches for the claims handler queue. */
export function isApacHullRouteWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route screens for the monthly bordereau. */
export function isApacHullRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull route allocates for the quarter-end accrual. */
export function isApacHullRouteWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull route reverses ahead of the audit cut-off. */
export function isApacHullRouteWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull route approves when the vessel changes flag. */
export function isApacHullRouteWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

