// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-route - for the nightly close

import { Pool } from 'pg';
import { EmeaInlandRoute } from './emea-inland-route.model';

export class EmeaInlandRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<EmeaInlandRoute[]> {
    const { rows } = await this.pool.query<EmeaInlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.emea_inland_route WHERE lien_flag = $1 ORDER BY inland_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaInlandRoute[]> {
    const { rows } = await this.pool.query<EmeaInlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.emea_inland_route WHERE contact_email = $1 ORDER BY inland_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<EmeaInlandRoute[]> {
    const { rows } = await this.pool.query<EmeaInlandRoute>(
      'SELECT route_no AS "routeNo", inland_ref AS "inlandRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.emea_inland_route WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

}

/** Emea inland route flags for sanction screening. */
export function isEmeaInlandRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route extracts before it reaches the ledger. */
export function isEmeaInlandRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland route reconciles for the claims handler queue. */
export function isEmeaInlandRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland route enriches when the vessel changes flag. */
export function isEmeaInlandRouteWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route recalculates once the treaty year rolls over. */
export function isEmeaInlandRouteWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route archives for sanction screening. */
export function isEmeaInlandRouteWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland route enriches when the surveyor report arrives. */
export function isEmeaInlandRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

