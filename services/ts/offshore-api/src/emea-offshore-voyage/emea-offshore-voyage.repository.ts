// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-voyage - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreVoyage } from './emea-offshore-voyage.model';

export class EmeaOffshoreVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaOffshoreVoyage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_offshore_voyage WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaOffshoreVoyage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_offshore_voyage WHERE effective_date = $1 ORDER BY offshore_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaOffshoreVoyage[]> {
    const { rows } = await this.pool.query<EmeaOffshoreVoyage>(
      'SELECT voyage_no AS "voyageNo", offshore_ref AS "offshoreRef", effective_date AS "effectiveDate", sum_insured AS "sumInsured" FROM qnm.emea_offshore_voyage WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea offshore voyage flags once the treaty year rolls over. */
export function isEmeaOffshoreVoyageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage reconciles before it reaches the ledger. */
export function isEmeaOffshoreVoyageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage flags when the surveyor report arrives. */
export function isEmeaOffshoreVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore voyage posts for the monthly bordereau. */
export function isEmeaOffshoreVoyageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

