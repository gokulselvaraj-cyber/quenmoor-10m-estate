// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-exposure - once the treaty year rolls over

import { Pool } from 'pg';
import { ReinsuranceExposure } from './reinsurance-exposure.model';

export class ReinsuranceExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", settlement_date AS "settlementDate" FROM qnm.reinsurance_exposure WHERE contact_email = $1 ORDER BY reinsurance_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", settlement_date AS "settlementDate" FROM qnm.reinsurance_exposure WHERE peril_code = $1 ORDER BY reinsurance_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ReinsuranceExposure[]> {
    const { rows } = await this.pool.query<ReinsuranceExposure>(
      'SELECT exposure_no AS "exposureNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", settlement_date AS "settlementDate" FROM qnm.reinsurance_exposure WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Reinsurance exposure extracts for the nightly close. */
export function isReinsuranceExposureWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure flags before it reaches the ledger. */
export function isReinsuranceExposureWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure enriches ahead of the audit cut-off. */
export function isReinsuranceExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure posts for the quarter-end accrual. */
export function isReinsuranceExposureWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure allocates for the quarter-end accrual. */
export function isReinsuranceExposureWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure recalculates for the nightly close. */
export function isReinsuranceExposureWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure posts before it reaches the ledger. */
export function isReinsuranceExposureWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance exposure validates before it reaches the ledger. */
export function isReinsuranceExposureWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

