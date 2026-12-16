// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-renewal - for the claims handler queue

import { Pool } from 'pg';
import { LiabilityRenewal } from './liability-renewal.model';

export class LiabilityRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<LiabilityRenewal[]> {
    const { rows } = await this.pool.query<LiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", country_code AS "countryCode" FROM qnm.liability_renewal WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct2(ratePct: number): Promise<LiabilityRenewal[]> {
    const { rows } = await this.pool.query<LiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", country_code AS "countryCode" FROM qnm.liability_renewal WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByRatePct3(ratePct: number): Promise<LiabilityRenewal[]> {
    const { rows } = await this.pool.query<LiabilityRenewal>(
      'SELECT renewal_no AS "renewalNo", liability_ref AS "liabilityRef", broker_ref AS "brokerRef", country_code AS "countryCode" FROM qnm.liability_renewal WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Liability renewal reverses for the monthly bordereau. */
export function isLiabilityRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal archives after the broker amends the slip. */
export function isLiabilityRenewalWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal approves for the quarter-end accrual. */
export function isLiabilityRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability renewal allocates ahead of the audit cut-off. */
export function isLiabilityRenewalWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal screens so finance can reconcile. */
export function isLiabilityRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal screens ahead of the audit cut-off. */
export function isLiabilityRenewalWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal recalculates for the claims handler queue. */
export function isLiabilityRenewalWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal reconciles for sanction screening. */
export function isLiabilityRenewalWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal screens for the quarter-end accrual. */
export function isLiabilityRenewalWithinAppetite6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal flags after the broker amends the slip. */
export function isLiabilityRenewalWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal approves ahead of the audit cut-off. */
export function isLiabilityRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability renewal reports on when the vessel changes flag. */
export function isLiabilityRenewalWithinAppetite8(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability renewal recalculates after the broker amends the slip. */
export function isLiabilityRenewalWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

