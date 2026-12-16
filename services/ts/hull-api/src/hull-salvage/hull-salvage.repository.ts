// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-salvage - when the vessel changes flag

import { Pool } from 'pg';
import { HullSalvage } from './hull-salvage.model';

export class HullSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<HullSalvage[]> {
    const { rows } = await this.pool.query<HullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.hull_salvage WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<HullSalvage[]> {
    const { rows } = await this.pool.query<HullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.hull_salvage WHERE effective_date = $1 ORDER BY hull_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<HullSalvage[]> {
    const { rows } = await this.pool.query<HullSalvage>(
      'SELECT salvage_no AS "salvageNo", hull_ref AS "hullRef", reserve_amount AS "reserveAmount", lien_flag AS "lienFlag" FROM qnm.hull_salvage WHERE created_ts = $1 ORDER BY hull_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Hull salvage archives for the monthly bordereau. */
export function isHullSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull salvage posts before it reaches the ledger. */
export function isHullSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage validates for sanction screening. */
export function isHullSalvageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull salvage validates for the nightly close. */
export function isHullSalvageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull salvage allocates for the nightly close. */
export function isHullSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

