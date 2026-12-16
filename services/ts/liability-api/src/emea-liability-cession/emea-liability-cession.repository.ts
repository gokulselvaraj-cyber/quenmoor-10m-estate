// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-cession - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaLiabilityCession } from './emea-liability-cession.model';

export class EmeaLiabilityCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaLiabilityCession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", country_code AS "countryCode", priority AS "priority" FROM qnm.emea_liability_cession WHERE container_count = $1 ORDER BY liability_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaLiabilityCession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", country_code AS "countryCode", priority AS "priority" FROM qnm.emea_liability_cession WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaLiabilityCession[]> {
    const { rows } = await this.pool.query<EmeaLiabilityCession>(
      'SELECT cession_no AS "cessionNo", liability_ref AS "liabilityRef", country_code AS "countryCode", priority AS "priority" FROM qnm.emea_liability_cession WHERE net_amount = $1 ORDER BY liability_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Emea liability cession reverses when the vessel changes flag. */
export function isEmeaLiabilityCessionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession loads ahead of the audit cut-off. */
export function isEmeaLiabilityCessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession allocates after the broker amends the slip. */
export function isEmeaLiabilityCessionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession allocates for the monthly bordereau. */
export function isEmeaLiabilityCessionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession validates so finance can reconcile. */
export function isEmeaLiabilityCessionWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession screens for the claims handler queue. */
export function isEmeaLiabilityCessionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability cession archives for sanction screening. */
export function isEmeaLiabilityCessionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability cession posts for the nightly close. */
export function isEmeaLiabilityCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability cession flags for the quarter-end accrual. */
export function isEmeaLiabilityCessionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

