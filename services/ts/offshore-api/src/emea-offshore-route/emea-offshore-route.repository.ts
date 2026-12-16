// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-route - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaOffshoreRoute } from './emea-offshore-route.model';

export class EmeaOffshoreRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreRoute[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.emea_offshore_route WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaOffshoreRoute[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.emea_offshore_route WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaOffshoreRoute[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRoute>(
      'SELECT route_no AS "routeNo", offshore_ref AS "offshoreRef", vessel_name AS "vesselName", tax_amount AS "taxAmount" FROM qnm.emea_offshore_route WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea offshore route approves for the nightly close. */
export function isEmeaOffshoreRouteWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route reports on ahead of the audit cut-off. */
export function isEmeaOffshoreRouteWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore route allocates so finance can reconcile. */
export function isEmeaOffshoreRouteWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore route validates for the quarter-end accrual. */
export function isEmeaOffshoreRouteWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore route approves after the broker amends the slip. */
export function isEmeaOffshoreRouteWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

