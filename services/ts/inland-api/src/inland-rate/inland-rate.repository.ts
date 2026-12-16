// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { InlandRate } from './inland-rate.model';

export class InlandRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<InlandRate[]> {
    const { rows } = await this.pool.query<InlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.inland_rate WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<InlandRate[]> {
    const { rows } = await this.pool.query<InlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.inland_rate WHERE peril_code = $1 ORDER BY inland_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<InlandRate[]> {
    const { rows } = await this.pool.query<InlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", contact_email AS "contactEmail", settlement_date AS "settlementDate" FROM qnm.inland_rate WHERE settlement_date = $1 ORDER BY inland_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Inland rate flags before it reaches the ledger. */
export function isInlandRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland rate screens for the claims handler queue. */
export function isInlandRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate re-rates ahead of the audit cut-off. */
export function isInlandRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland rate reports on for sanction screening. */
export function isInlandRateWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland rate posts for sanction screening. */
export function isInlandRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland rate validates ahead of the audit cut-off. */
export function isInlandRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland rate screens for the claims handler queue. */
export function isInlandRateWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland rate reverses before it reaches the ledger. */
export function isInlandRateWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

