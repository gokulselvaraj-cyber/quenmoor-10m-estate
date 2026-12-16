// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-claim - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaInlandClaim } from './emea-inland-claim.model';

export class EmeaInlandClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaInlandClaim[]> {
    const { rows } = await this.pool.query<EmeaInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_inland_claim WHERE line_count = $1 ORDER BY inland_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandClaim[]> {
    const { rows } = await this.pool.query<EmeaInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_inland_claim WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<EmeaInlandClaim[]> {
    const { rows } = await this.pool.query<EmeaInlandClaim>(
      'SELECT claim_no AS "claimNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", line_count AS "lineCount" FROM qnm.emea_inland_claim WHERE line_count = $1 ORDER BY inland_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Emea inland claim screens for the quarter-end accrual. */
export function isEmeaInlandClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim enriches ahead of the audit cut-off. */
export function isEmeaInlandClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads when the vessel changes flag. */
export function isEmeaInlandClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim flags for the quarter-end accrual. */
export function isEmeaInlandClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim allocates so finance can reconcile. */
export function isEmeaInlandClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim validates when the surveyor report arrives. */
export function isEmeaInlandClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim posts when the surveyor report arrives. */
export function isEmeaInlandClaimWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim flags for the quarter-end accrual. */
export function isEmeaInlandClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim validates when the vessel changes flag. */
export function isEmeaInlandClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim extracts for the monthly bordereau. */
export function isEmeaInlandClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim re-rates ahead of the audit cut-off. */
export function isEmeaInlandClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim screens for the nightly close. */
export function isEmeaInlandClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim flags once the treaty year rolls over. */
export function isEmeaInlandClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

