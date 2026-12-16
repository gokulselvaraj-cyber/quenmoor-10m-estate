// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-endorsement - for sanction screening

import { Pool } from 'pg';
import { EmeaOffshoreEndorsement } from './emea-offshore-endorsement.model';

export class EmeaOffshoreEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_offshore_endorsement WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_offshore_endorsement WHERE remarks = $1 ORDER BY offshore_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaOffshoreEndorsement[]> {
    const { rows } = await this.pool.query<EmeaOffshoreEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.emea_offshore_endorsement WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Emea offshore endorsement validates before it reaches the ledger. */
export function isEmeaOffshoreEndorsementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reports on for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement allocates after the broker amends the slip. */
export function isEmeaOffshoreEndorsementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement extracts ahead of the audit cut-off. */
export function isEmeaOffshoreEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement flags for the claims handler queue. */
export function isEmeaOffshoreEndorsementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement approves when the surveyor report arrives. */
export function isEmeaOffshoreEndorsementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement recalculates so finance can reconcile. */
export function isEmeaOffshoreEndorsementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement flags for the claims handler queue. */
export function isEmeaOffshoreEndorsementWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement allocates after the broker amends the slip. */
export function isEmeaOffshoreEndorsementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement reverses before it reaches the ledger. */
export function isEmeaOffshoreEndorsementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement approves for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement extracts once the treaty year rolls over. */
export function isEmeaOffshoreEndorsementWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore endorsement enriches for the monthly bordereau. */
export function isEmeaOffshoreEndorsementWithinTolerance6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

