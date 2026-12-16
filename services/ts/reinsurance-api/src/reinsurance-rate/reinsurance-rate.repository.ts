// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-rate - ahead of the audit cut-off

import { Pool } from 'pg';
import { ReinsuranceRate } from './reinsurance-rate.model';

export class ReinsuranceRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ReinsuranceRate[]> {
    const { rows } = await this.pool.query<ReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.reinsurance_rate WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ReinsuranceRate[]> {
    const { rows } = await this.pool.query<ReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.reinsurance_rate WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<ReinsuranceRate[]> {
    const { rows } = await this.pool.query<ReinsuranceRate>(
      'SELECT rate_no AS "rateNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.reinsurance_rate WHERE gross_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Reinsurance rate archives ahead of the audit cut-off. */
export function isReinsuranceRateWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate enriches for the nightly close. */
export function isReinsuranceRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate archives when the surveyor report arrives. */
export function isReinsuranceRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate validates for sanction screening. */
export function isReinsuranceRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate recalculates before it reaches the ledger. */
export function isReinsuranceRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate posts for the quarter-end accrual. */
export function isReinsuranceRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate reconciles for the nightly close. */
export function isReinsuranceRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate approves after the broker amends the slip. */
export function isReinsuranceRateWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate reconciles when the vessel changes flag. */
export function isReinsuranceRateWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate loads for sanction screening. */
export function isReinsuranceRateWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance rate enriches once the treaty year rolls over. */
export function isReinsuranceRateWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance rate loads for the claims handler queue. */
export function isReinsuranceRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

