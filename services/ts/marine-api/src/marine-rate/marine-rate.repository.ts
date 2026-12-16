// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-rate - before it reaches the ledger

import { Pool } from 'pg';
import { MarineRate } from './marine-rate.model';

export class MarineRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<MarineRate[]> {
    const { rows } = await this.pool.query<MarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.marine_rate WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarineRate[]> {
    const { rows } = await this.pool.query<MarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.marine_rate WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<MarineRate[]> {
    const { rows } = await this.pool.query<MarineRate>(
      'SELECT rate_no AS "rateNo", marine_ref AS "marineRef", expiry_date AS "expiryDate", deductible_amount AS "deductibleAmount" FROM qnm.marine_rate WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Marine rate archives when the vessel changes flag. */
export function isMarineRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine rate reverses for the nightly close. */
export function isMarineRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine rate flags for the monthly bordereau. */
export function isMarineRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate reconciles for the quarter-end accrual. */
export function isMarineRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine rate posts after the broker amends the slip. */
export function isMarineRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate enriches for the nightly close. */
export function isMarineRateWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine rate reverses so finance can reconcile. */
export function isMarineRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate validates once the treaty year rolls over. */
export function isMarineRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine rate recalculates for the nightly close. */
export function isMarineRateWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine rate posts after the broker amends the slip. */
export function isMarineRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine rate extracts for the claims handler queue. */
export function isMarineRateWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

