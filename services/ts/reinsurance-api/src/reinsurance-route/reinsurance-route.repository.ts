// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-route - for the quarter-end accrual

import { Pool } from 'pg';
import { ReinsuranceRoute } from './reinsurance-route.model';

export class ReinsuranceRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByRouteNo(routeNo: string): Promise<ReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.reinsurance_route WHERE route_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [routeNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.reinsurance_route WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ReinsuranceRoute[]> {
    const { rows } = await this.pool.query<ReinsuranceRoute>(
      'SELECT route_no AS "routeNo", reinsurance_ref AS "reinsuranceRef", created_by AS "createdBy", tax_amount AS "taxAmount" FROM qnm.reinsurance_route WHERE quantity = $1 ORDER BY reinsurance_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Reinsurance route reverses before it reaches the ledger. */
export function isReinsuranceRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route screens before it reaches the ledger. */
export function isReinsuranceRouteWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route validates before it reaches the ledger. */
export function isReinsuranceRouteWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance route re-rates after the broker amends the slip. */
export function isReinsuranceRouteWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance route loads when the vessel changes flag. */
export function isReinsuranceRouteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance route posts before it reaches the ledger. */
export function isReinsuranceRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

