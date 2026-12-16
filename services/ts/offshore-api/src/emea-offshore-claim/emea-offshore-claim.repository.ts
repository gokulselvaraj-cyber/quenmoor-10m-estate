// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-claim - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreClaim } from './emea-offshore-claim.model';

export class EmeaOffshoreClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaOffshoreClaim[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_offshore_claim WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreClaim[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_offshore_claim WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaOffshoreClaim[]> {
    const { rows } = await this.pool.query<EmeaOffshoreClaim>(
      'SELECT claim_no AS "claimNo", offshore_ref AS "offshoreRef", priority AS "priority", tax_amount AS "taxAmount" FROM qnm.emea_offshore_claim WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea offshore claim screens once the treaty year rolls over. */
export function isEmeaOffshoreClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim archives for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim approves when the surveyor report arrives. */
export function isEmeaOffshoreClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reverses for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reconciles before it reaches the ledger. */
export function isEmeaOffshoreClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reports on after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim screens for sanction screening. */
export function isEmeaOffshoreClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim re-rates for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reports on for the claims handler queue. */
export function isEmeaOffshoreClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim screens once the treaty year rolls over. */
export function isEmeaOffshoreClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

