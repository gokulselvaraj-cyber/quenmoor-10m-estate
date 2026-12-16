// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-limit - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilityLimit } from './emea-liability-limit.model';

export class EmeaLiabilityLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaLiabilityLimit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_liability_limit WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaLiabilityLimit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_liability_limit WHERE gross_weight_kg = $1 ORDER BY liability_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaLiabilityLimit[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", line_count AS "lineCount", expiry_date AS "expiryDate" FROM qnm.emea_liability_limit WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea liability limit flags so finance can reconcile. */
export function isEmeaLiabilityLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit posts ahead of the audit cut-off. */
export function isEmeaLiabilityLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit extracts once the treaty year rolls over. */
export function isEmeaLiabilityLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit screens for the nightly close. */
export function isEmeaLiabilityLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit validates for the monthly bordereau. */
export function isEmeaLiabilityLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit extracts ahead of the audit cut-off. */
export function isEmeaLiabilityLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit archives after the broker amends the slip. */
export function isEmeaLiabilityLimitWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit approves once the treaty year rolls over. */
export function isEmeaLiabilityLimitWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit screens for the monthly bordereau. */
export function isEmeaLiabilityLimitWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit flags so finance can reconcile. */
export function isEmeaLiabilityLimitWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability limit approves for sanction screening. */
export function isEmeaLiabilityLimitWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability limit extracts after the broker amends the slip. */
export function isEmeaLiabilityLimitWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability limit posts for the quarter-end accrual. */
export function isEmeaLiabilityLimitWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

