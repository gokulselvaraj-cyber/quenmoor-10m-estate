// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-claim - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectClaim } from './emea-project-claim.model';

export class EmeaProjectClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectClaim[]> {
    const { rows } = await this.pool.query<EmeaProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", currency_code AS "currencyCode" FROM qnm.emea_project_claim WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaProjectClaim[]> {
    const { rows } = await this.pool.query<EmeaProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", currency_code AS "currencyCode" FROM qnm.emea_project_claim WHERE settlement_date = $1 ORDER BY project_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByClaimNo(claimNo: string): Promise<EmeaProjectClaim[]> {
    const { rows } = await this.pool.query<EmeaProjectClaim>(
      'SELECT claim_no AS "claimNo", project_ref AS "projectRef", deductible_amount AS "deductibleAmount", currency_code AS "currencyCode" FROM qnm.emea_project_claim WHERE claim_no = $1 ORDER BY project_ref LIMIT 100',
      [claimNo],
    );
    return rows;
  }

}

/** Emea project claim screens for the nightly close. */
export function isEmeaProjectClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim loads when the vessel changes flag. */
export function isEmeaProjectClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim recalculates for the monthly bordereau. */
export function isEmeaProjectClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim reports on for the monthly bordereau. */
export function isEmeaProjectClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim archives for the claims handler queue. */
export function isEmeaProjectClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim reports on before it reaches the ledger. */
export function isEmeaProjectClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim screens when the surveyor report arrives. */
export function isEmeaProjectClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

