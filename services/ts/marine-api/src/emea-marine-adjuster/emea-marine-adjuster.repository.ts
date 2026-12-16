// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-adjuster - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaMarineAdjuster } from './emea-marine-adjuster.model';

export class EmeaMarineAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaMarineAdjuster[]> {
    const { rows } = await this.pool.query<EmeaMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_marine_adjuster WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineAdjuster[]> {
    const { rows } = await this.pool.query<EmeaMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_marine_adjuster WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<EmeaMarineAdjuster[]> {
    const { rows } = await this.pool.query<EmeaMarineAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", marine_ref AS "marineRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_marine_adjuster WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea marine adjuster extracts when the vessel changes flag. */
export function isEmeaMarineAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster allocates before it reaches the ledger. */
export function isEmeaMarineAdjusterWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster reports on so finance can reconcile. */
export function isEmeaMarineAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster re-rates when the vessel changes flag. */
export function isEmeaMarineAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster loads once the treaty year rolls over. */
export function isEmeaMarineAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster loads after the broker amends the slip. */
export function isEmeaMarineAdjusterWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates for the nightly close. */
export function isEmeaMarineAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster allocates for the claims handler queue. */
export function isEmeaMarineAdjusterWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster enriches when the surveyor report arrives. */
export function isEmeaMarineAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine adjuster recalculates for the claims handler queue. */
export function isEmeaMarineAdjusterWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

