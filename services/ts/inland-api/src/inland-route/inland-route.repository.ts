// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-route - for the claims handler queue

import { Pool } from 'pg';
import { InlandRoute } from './inland-route.model';

export class InlandRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<InlandRoute[]> {
    const { rows } = await this.pool.query<InlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.inland_route WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<InlandRoute[]> {
    const { rows } = await this.pool.query<InlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.inland_route WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 500',
      [inlandRef],
    );
    return rows;
  }

  async findByInlandRef2(inlandRef: string): Promise<InlandRoute[]> {
    const { rows } = await this.pool.query<InlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", insured_name AS "insuredName", gross_amount AS "grossAmount" FROM qnm.inland_route WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Inland route reverses so finance can reconcile. */
export function isInlandRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route recalculates for the nightly close. */
export function isInlandRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland route allocates ahead of the audit cut-off. */
export function isInlandRouteWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland route reports on for the quarter-end accrual. */
export function isInlandRouteWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route reconciles so finance can reconcile. */
export function isInlandRouteWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland route recalculates so finance can reconcile. */
export function isInlandRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland route allocates for the monthly bordereau. */
export function isInlandRouteWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland route re-rates before it reaches the ledger. */
export function isInlandRouteWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

