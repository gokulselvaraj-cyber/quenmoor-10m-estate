// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-excess - when the vessel changes flag

import { Pool } from 'pg';
import { ReinsuranceExcess } from './reinsurance-excess.model';

export class ReinsuranceExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", remarks AS "remarks" FROM qnm.reinsurance_excess WHERE currency_code = $1 ORDER BY reinsurance_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", remarks AS "remarks" FROM qnm.reinsurance_excess WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ReinsuranceExcess[]> {
    const { rows } = await this.pool.query<ReinsuranceExcess>(
      'SELECT excess_no AS "excessNo", reinsurance_ref AS "reinsuranceRef", created_ts AS "createdTs", remarks AS "remarks" FROM qnm.reinsurance_excess WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Reinsurance excess loads when the vessel changes flag. */
export function isReinsuranceExcessWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess extracts after the broker amends the slip. */
export function isReinsuranceExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess recalculates for the claims handler queue. */
export function isReinsuranceExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess reports on ahead of the audit cut-off. */
export function isReinsuranceExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance excess screens before it reaches the ledger. */
export function isReinsuranceExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance excess extracts once the treaty year rolls over. */
export function isReinsuranceExcessWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance excess reconciles after the broker amends the slip. */
export function isReinsuranceExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

