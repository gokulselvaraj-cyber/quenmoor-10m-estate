// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-commission - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacMarineCommission } from './apac-marine-commission.model';

export class ApacMarineCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacMarineCommission[]> {
    const { rows } = await this.pool.query<ApacMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", line_count AS "lineCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_marine_commission WHERE expiry_date = $1 ORDER BY marine_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacMarineCommission[]> {
    const { rows } = await this.pool.query<ApacMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", line_count AS "lineCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_marine_commission WHERE gross_weight_kg = $1 ORDER BY marine_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacMarineCommission[]> {
    const { rows } = await this.pool.query<ApacMarineCommission>(
      'SELECT commission_no AS "commissionNo", marine_ref AS "marineRef", line_count AS "lineCount", cancelled_flag AS "cancelledFlag" FROM qnm.apac_marine_commission WHERE cancelled_flag = $1 ORDER BY marine_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac marine commission loads so finance can reconcile. */
export function isApacMarineCommissionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission allocates once the treaty year rolls over. */
export function isApacMarineCommissionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission reverses once the treaty year rolls over. */
export function isApacMarineCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission validates after the broker amends the slip. */
export function isApacMarineCommissionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission enriches for the nightly close. */
export function isApacMarineCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission allocates after the broker amends the slip. */
export function isApacMarineCommissionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission approves ahead of the audit cut-off. */
export function isApacMarineCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission recalculates when the surveyor report arrives. */
export function isApacMarineCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine commission allocates for the quarter-end accrual. */
export function isApacMarineCommissionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine commission allocates for the nightly close. */
export function isApacMarineCommissionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission posts after the broker amends the slip. */
export function isApacMarineCommissionWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine commission re-rates when the surveyor report arrives. */
export function isApacMarineCommissionWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

