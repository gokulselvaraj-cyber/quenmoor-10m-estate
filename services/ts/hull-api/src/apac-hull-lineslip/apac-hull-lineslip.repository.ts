// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-lineslip - before it reaches the ledger

import { Pool } from 'pg';
import { ApacHullLineslip } from './apac-hull-lineslip.model';

export class ApacHullLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacHullLineslip[]> {
    const { rows } = await this.pool.query<ApacHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.apac_hull_lineslip WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacHullLineslip[]> {
    const { rows } = await this.pool.query<ApacHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.apac_hull_lineslip WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ApacHullLineslip[]> {
    const { rows } = await this.pool.query<ApacHullLineslip>(
      'SELECT lineslip_no AS "lineslipNo", hull_ref AS "hullRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.apac_hull_lineslip WHERE currency_code = $1 ORDER BY hull_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac hull lineslip re-rates for the monthly bordereau. */
export function isApacHullLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip extracts ahead of the audit cut-off. */
export function isApacHullLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip enriches when the vessel changes flag. */
export function isApacHullLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip flags for the claims handler queue. */
export function isApacHullLineslipWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip reverses for sanction screening. */
export function isApacHullLineslipWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip recalculates for sanction screening. */
export function isApacHullLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull lineslip validates after the broker amends the slip. */
export function isApacHullLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

