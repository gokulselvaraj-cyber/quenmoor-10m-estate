// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-salvage - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreSalvage } from './emea-offshore-salvage.model';

export class EmeaOffshoreSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaOffshoreSalvage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", expiry_date AS "expiryDate" FROM qnm.emea_offshore_salvage WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaOffshoreSalvage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", expiry_date AS "expiryDate" FROM qnm.emea_offshore_salvage WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaOffshoreSalvage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", expiry_date AS "expiryDate" FROM qnm.emea_offshore_salvage WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea offshore salvage archives for the quarter-end accrual. */
export function isEmeaOffshoreSalvageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage extracts so finance can reconcile. */
export function isEmeaOffshoreSalvageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage flags once the treaty year rolls over. */
export function isEmeaOffshoreSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore salvage reverses ahead of the audit cut-off. */
export function isEmeaOffshoreSalvageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

