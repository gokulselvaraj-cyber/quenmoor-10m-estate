// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-rate - for the claims handler queue

import { Pool } from 'pg';
import { EmeaLiabilityRate } from './emea-liability-rate.model';

export class EmeaLiabilityRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByRateNo(rateNo: string): Promise<EmeaLiabilityRate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cancelled_flag AS "cancelledFlag" FROM qnm.emea_liability_rate WHERE rate_no = $1 ORDER BY liability_ref LIMIT 500',
      [rateNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaLiabilityRate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cancelled_flag AS "cancelledFlag" FROM qnm.emea_liability_rate WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<EmeaLiabilityRate[]> {
    const { rows } = await this.pool.query<EmeaLiabilityRate>(
      'SELECT rate_no AS "rateNo", liability_ref AS "liabilityRef", created_ts AS "createdTs", cancelled_flag AS "cancelledFlag" FROM qnm.emea_liability_rate WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Emea liability rate posts for the nightly close. */
export function isEmeaLiabilityRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate archives for sanction screening. */
export function isEmeaLiabilityRateWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate reconciles before it reaches the ledger. */
export function isEmeaLiabilityRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate extracts for the nightly close. */
export function isEmeaLiabilityRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability rate re-rates when the surveyor report arrives. */
export function isEmeaLiabilityRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate enriches before it reaches the ledger. */
export function isEmeaLiabilityRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability rate archives for the claims handler queue. */
export function isEmeaLiabilityRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

