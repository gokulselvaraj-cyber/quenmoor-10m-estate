// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-exposure - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaHullExposure } from './emea-hull-exposure.model';

export class EmeaHullExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaHullExposure[]> {
    const { rows } = await this.pool.query<EmeaHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_hull_exposure WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullExposure[]> {
    const { rows } = await this.pool.query<EmeaHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_hull_exposure WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaHullExposure[]> {
    const { rows } = await this.pool.query<EmeaHullExposure>(
      'SELECT exposure_no AS "exposureNo", hull_ref AS "hullRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.emea_hull_exposure WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea hull exposure archives for the claims handler queue. */
export function isEmeaHullExposureWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure reverses before it reaches the ledger. */
export function isEmeaHullExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure archives for sanction screening. */
export function isEmeaHullExposureWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull exposure recalculates when the vessel changes flag. */
export function isEmeaHullExposureWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure enriches ahead of the audit cut-off. */
export function isEmeaHullExposureWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull exposure archives so finance can reconcile. */
export function isEmeaHullExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull exposure reports on for the nightly close. */
export function isEmeaHullExposureWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

