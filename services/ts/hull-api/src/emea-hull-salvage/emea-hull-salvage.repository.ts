// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-salvage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullSalvage } from './emea-hull-salvage.model';

export class EmeaHullSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByHullRef(hullRef: string): Promise<EmeaHullSalvage[]> {
    const { rows } = await this.pool.query<EmeaHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", peril_code AS "perilCode", expiry_date AS "expiryDate" FROM qnm.emea_hull_salvage WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaHullSalvage[]> {
    const { rows } = await this.pool.query<EmeaHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", peril_code AS "perilCode", expiry_date AS "expiryDate" FROM qnm.emea_hull_salvage WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<EmeaHullSalvage[]> {
    const { rows } = await this.pool.query<EmeaHullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", peril_code AS "perilCode", expiry_date AS "expiryDate" FROM qnm.emea_hull_salvage WHERE updated_ts = $1 ORDER BY hull_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Emea hull salvage reconciles after the broker amends the slip. */
export function isEmeaHullSalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull salvage allocates ahead of the audit cut-off. */
export function isEmeaHullSalvageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage approves after the broker amends the slip. */
export function isEmeaHullSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull salvage reconciles when the surveyor report arrives. */
export function isEmeaHullSalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage reports on once the treaty year rolls over. */
export function isEmeaHullSalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage recalculates once the treaty year rolls over. */
export function isEmeaHullSalvageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage validates so finance can reconcile. */
export function isEmeaHullSalvageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull salvage approves when the surveyor report arrives. */
export function isEmeaHullSalvageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull salvage allocates for sanction screening. */
export function isEmeaHullSalvageWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull salvage recalculates once the treaty year rolls over. */
export function isEmeaHullSalvageWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull salvage archives for sanction screening. */
export function isEmeaHullSalvageWithinTolerance7(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

