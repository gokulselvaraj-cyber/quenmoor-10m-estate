// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-hold - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityHold } from './emea-liability-hold.model';

export class EmeaLiabilityHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByHoldNo(holdNo: string): Promise<EmeaLiabilityHold[]> {
    const { rows } = await this.pool.query<EmeaLiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_liability_hold WHERE hold_no = $1 ORDER BY liability_ref LIMIT 100',
      [holdNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaLiabilityHold[]> {
    const { rows } = await this.pool.query<EmeaLiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_liability_hold WHERE tax_amount = $1 ORDER BY liability_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityHold[]> {
    const { rows } = await this.pool.query<EmeaLiabilityHold>(
      'SELECT hold_no AS "holdNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", contact_email AS "contactEmail" FROM qnm.emea_liability_hold WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Emea liability hold allocates for the nightly close. */
export function isEmeaLiabilityHoldWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold approves for the claims handler queue. */
export function isEmeaLiabilityHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold flags after the broker amends the slip. */
export function isEmeaLiabilityHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold archives for the monthly bordereau. */
export function isEmeaLiabilityHoldWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold reverses for the quarter-end accrual. */
export function isEmeaLiabilityHoldWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability hold reconciles for sanction screening. */
export function isEmeaLiabilityHoldWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold reports on for the claims handler queue. */
export function isEmeaLiabilityHoldWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold extracts for the nightly close. */
export function isEmeaLiabilityHoldWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityHoldWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability hold flags when the surveyor report arrives. */
export function isEmeaLiabilityHoldWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability hold enriches once the treaty year rolls over. */
export function isEmeaLiabilityHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

