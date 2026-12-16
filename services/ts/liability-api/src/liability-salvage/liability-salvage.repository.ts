// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-salvage - once the treaty year rolls over

import { Pool } from 'pg';
import { LiabilitySalvage } from './liability-salvage.model';

export class LiabilitySalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySalvageNo(salvageNo: string): Promise<LiabilitySalvage[]> {
    const { rows } = await this.pool.query<LiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", priority AS "priority", vessel_name AS "vesselName" FROM qnm.liability_salvage WHERE salvage_no = $1 ORDER BY liability_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilitySalvage[]> {
    const { rows } = await this.pool.query<LiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", priority AS "priority", vessel_name AS "vesselName" FROM qnm.liability_salvage WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<LiabilitySalvage[]> {
    const { rows } = await this.pool.query<LiabilitySalvage>(
      'SELECT salvage_no AS "salvageNo", liability_ref AS "liabilityRef", priority AS "priority", vessel_name AS "vesselName" FROM qnm.liability_salvage WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Liability salvage reconciles when the vessel changes flag. */
export function isLiabilitySalvageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage posts for sanction screening. */
export function isLiabilitySalvageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability salvage flags ahead of the audit cut-off. */
export function isLiabilitySalvageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability salvage approves when the surveyor report arrives. */
export function isLiabilitySalvageWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

