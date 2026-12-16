// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-route - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaMarineRoute } from './emea-marine-route.model';

export class EmeaMarineRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaMarineRoute[]> {
    const { rows } = await this.pool.query<EmeaMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", insured_name AS "insuredName" FROM qnm.emea_marine_route WHERE created_by = $1 ORDER BY marine_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaMarineRoute[]> {
    const { rows } = await this.pool.query<EmeaMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", insured_name AS "insuredName" FROM qnm.emea_marine_route WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaMarineRoute[]> {
    const { rows } = await this.pool.query<EmeaMarineRoute>(
      'SELECT route_no AS "routeNo", marine_ref AS "marineRef", approved_flag AS "approvedFlag", insured_name AS "insuredName" FROM qnm.emea_marine_route WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea marine route reverses when the vessel changes flag. */
export function isEmeaMarineRouteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route reconciles for the nightly close. */
export function isEmeaMarineRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route flags for the nightly close. */
export function isEmeaMarineRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route validates after the broker amends the slip. */
export function isEmeaMarineRouteWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine route recalculates before it reaches the ledger. */
export function isEmeaMarineRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route allocates ahead of the audit cut-off. */
export function isEmeaMarineRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route posts for the monthly bordereau. */
export function isEmeaMarineRouteWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route screens before it reaches the ledger. */
export function isEmeaMarineRouteWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine route loads once the treaty year rolls over. */
export function isEmeaMarineRouteWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine route loads when the surveyor report arrives. */
export function isEmeaMarineRouteWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

