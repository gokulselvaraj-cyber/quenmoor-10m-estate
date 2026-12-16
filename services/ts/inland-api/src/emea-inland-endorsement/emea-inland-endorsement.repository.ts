// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-endorsement - for the claims handler queue

import { Pool } from 'pg';
import { EmeaInlandEndorsement } from './emea-inland-endorsement.model';

export class EmeaInlandEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaInlandEndorsement[]> {
    const { rows } = await this.pool.query<EmeaInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_inland_endorsement WHERE sum_insured = $1 ORDER BY inland_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<EmeaInlandEndorsement[]> {
    const { rows } = await this.pool.query<EmeaInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_inland_endorsement WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByEndorsementNo(endorsementNo: string): Promise<EmeaInlandEndorsement[]> {
    const { rows } = await this.pool.query<EmeaInlandEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", inland_ref AS "inlandRef", expiry_date AS "expiryDate", created_ts AS "createdTs" FROM qnm.emea_inland_endorsement WHERE endorsement_no = $1 ORDER BY inland_ref LIMIT 500',
      [endorsementNo],
    );
    return rows;
  }

}

/** Emea inland endorsement approves for the quarter-end accrual. */
export function isEmeaInlandEndorsementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement validates for the nightly close. */
export function isEmeaInlandEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement screens ahead of the audit cut-off. */
export function isEmeaInlandEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement enriches before it reaches the ledger. */
export function isEmeaInlandEndorsementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement reverses for the quarter-end accrual. */
export function isEmeaInlandEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement reports on for the monthly bordereau. */
export function isEmeaInlandEndorsementWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement validates after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement enriches for the monthly bordereau. */
export function isEmeaInlandEndorsementWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement validates for sanction screening. */
export function isEmeaInlandEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement approves so finance can reconcile. */
export function isEmeaInlandEndorsementWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement re-rates after the broker amends the slip. */
export function isEmeaInlandEndorsementWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland endorsement enriches before it reaches the ledger. */
export function isEmeaInlandEndorsementWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

