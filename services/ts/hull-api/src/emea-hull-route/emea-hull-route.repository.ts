// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-route - for the nightly close

import { Pool } from 'pg';
import { EmeaHullRoute } from './emea-hull-route.model';

export class EmeaHullRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaHullRoute[]> {
    const { rows } = await this.pool.query<EmeaHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_hull_route WHERE gross_amount = $1 ORDER BY hull_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaHullRoute[]> {
    const { rows } = await this.pool.query<EmeaHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_hull_route WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaHullRoute[]> {
    const { rows } = await this.pool.query<EmeaHullRoute>(
      'SELECT route_no AS "routeNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", container_count AS "containerCount" FROM qnm.emea_hull_route WHERE country_code = $1 ORDER BY hull_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Emea hull route reconciles for the claims handler queue. */
export function isEmeaHullRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route allocates ahead of the audit cut-off. */
export function isEmeaHullRouteWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route loads for the quarter-end accrual. */
export function isEmeaHullRouteWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route posts for sanction screening. */
export function isEmeaHullRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route validates before it reaches the ledger. */
export function isEmeaHullRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull route reconciles ahead of the audit cut-off. */
export function isEmeaHullRouteWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull route recalculates after the broker amends the slip. */
export function isEmeaHullRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route archives so finance can reconcile. */
export function isEmeaHullRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route loads for sanction screening. */
export function isEmeaHullRouteWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route posts ahead of the audit cut-off. */
export function isEmeaHullRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull route allocates when the surveyor report arrives. */
export function isEmeaHullRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

