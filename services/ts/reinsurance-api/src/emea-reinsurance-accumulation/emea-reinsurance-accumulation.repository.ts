// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-accumulation - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaReinsuranceAccumulation } from './emea-reinsurance-accumulation.model';

export class EmeaReinsuranceAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<EmeaReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.emea_reinsurance_accumulation WHERE accumulation_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.emea_reinsurance_accumulation WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaReinsuranceAccumulation[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", reinsurance_ref AS "reinsuranceRef", effective_date AS "effectiveDate", created_ts AS "createdTs" FROM qnm.emea_reinsurance_accumulation WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea reinsurance accumulation allocates when the vessel changes flag. */
export function isEmeaReinsuranceAccumulationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reports on after the broker amends the slip. */
export function isEmeaReinsuranceAccumulationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reconciles once the treaty year rolls over. */
export function isEmeaReinsuranceAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reverses after the broker amends the slip. */
export function isEmeaReinsuranceAccumulationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation validates before it reaches the ledger. */
export function isEmeaReinsuranceAccumulationWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation archives for the nightly close. */
export function isEmeaReinsuranceAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation flags when the surveyor report arrives. */
export function isEmeaReinsuranceAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation reports on before it reaches the ledger. */
export function isEmeaReinsuranceAccumulationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation screens for the monthly bordereau. */
export function isEmeaReinsuranceAccumulationWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation posts before it reaches the ledger. */
export function isEmeaReinsuranceAccumulationWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea reinsurance accumulation enriches when the surveyor report arrives. */
export function isEmeaReinsuranceAccumulationWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

