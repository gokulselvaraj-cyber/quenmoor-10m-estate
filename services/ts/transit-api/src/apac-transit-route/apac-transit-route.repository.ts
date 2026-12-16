// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-route - for the monthly bordereau

import { Pool } from 'pg';
import { ApacTransitRoute } from './apac-transit-route.model';

export class ApacTransitRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacTransitRoute[]> {
    const { rows } = await this.pool.query<ApacTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.apac_transit_route WHERE voyage_ref = $1 ORDER BY transit_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacTransitRoute[]> {
    const { rows } = await this.pool.query<ApacTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.apac_transit_route WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacTransitRoute[]> {
    const { rows } = await this.pool.query<ApacTransitRoute>(
      'SELECT route_no AS "routeNo", transit_ref AS "transitRef", voyage_ref AS "voyageRef", expiry_date AS "expiryDate" FROM qnm.apac_transit_route WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac transit route archives when the surveyor report arrives. */
export function isApacTransitRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit route approves after the broker amends the slip. */
export function isApacTransitRouteWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route reconciles after the broker amends the slip. */
export function isApacTransitRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit route allocates for the monthly bordereau. */
export function isApacTransitRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route reconciles for the quarter-end accrual. */
export function isApacTransitRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit route flags for the claims handler queue. */
export function isApacTransitRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

