// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-route - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaCargoRoute } from './emea-cargo-route.model';

export class EmeaCargoRouteRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaCargoRoute[]> {
    const { rows } = await this.pool.query<EmeaCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_route WHERE line_count = $1 ORDER BY cargo_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaCargoRoute[]> {
    const { rows } = await this.pool.query<EmeaCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_route WHERE container_count = $1 ORDER BY cargo_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaCargoRoute[]> {
    const { rows } = await this.pool.query<EmeaCargoRoute>(
      'SELECT route_no AS "routeNo", cargo_ref AS "cargoRef", effective_date AS "effectiveDate", approved_flag AS "approvedFlag" FROM qnm.emea_cargo_route WHERE created_by = $1 ORDER BY cargo_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea cargo route flags so finance can reconcile. */
export function isEmeaCargoRouteWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route reports on for the quarter-end accrual. */
export function isEmeaCargoRouteWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route flags for the monthly bordereau. */
export function isEmeaCargoRouteWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route recalculates for the monthly bordereau. */
export function isEmeaCargoRouteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route re-rates when the surveyor report arrives. */
export function isEmeaCargoRouteWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo route reports on when the surveyor report arrives. */
export function isEmeaCargoRouteWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo route extracts once the treaty year rolls over. */
export function isEmeaCargoRouteWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo route enriches when the vessel changes flag. */
export function isEmeaCargoRouteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

