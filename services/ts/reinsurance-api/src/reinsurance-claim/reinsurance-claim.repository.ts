// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-claim - before it reaches the ledger

import { Pool } from 'pg';
import { ReinsuranceClaim } from './reinsurance-claim.model';

export class ReinsuranceClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<ReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", cargo_class AS "cargoClass" FROM qnm.reinsurance_claim WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByClaimNo(claimNo: string): Promise<ReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", cargo_class AS "cargoClass" FROM qnm.reinsurance_claim WHERE claim_no = $1 ORDER BY reinsurance_ref LIMIT 100',
      [claimNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<ReinsuranceClaim[]> {
    const { rows } = await this.pool.query<ReinsuranceClaim>(
      'SELECT claim_no AS "claimNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", cargo_class AS "cargoClass" FROM qnm.reinsurance_claim WHERE settlement_date = $1 ORDER BY reinsurance_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Reinsurance claim re-rates after the broker amends the slip. */
export function isReinsuranceClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags so finance can reconcile. */
export function isReinsuranceClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim validates after the broker amends the slip. */
export function isReinsuranceClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim archives for the monthly bordereau. */
export function isReinsuranceClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance claim validates after the broker amends the slip. */
export function isReinsuranceClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim posts for the monthly bordereau. */
export function isReinsuranceClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance claim flags when the vessel changes flag. */
export function isReinsuranceClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance claim archives for the nightly close. */
export function isReinsuranceClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

