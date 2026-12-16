// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-limit - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilityLimit } from './apac-liability-limit.model';

export class ApacLiabilityLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<ApacLiabilityLimit[]> {
    const { rows } = await this.pool.query<ApacLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", remarks AS "remarks", currency_code AS "currencyCode" FROM qnm.apac_liability_limit WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityLimit[]> {
    const { rows } = await this.pool.query<ApacLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", remarks AS "remarks", currency_code AS "currencyCode" FROM qnm.apac_liability_limit WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilityLimit[]> {
    const { rows } = await this.pool.query<ApacLiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", remarks AS "remarks", currency_code AS "currencyCode" FROM qnm.apac_liability_limit WHERE remarks = $1 ORDER BY liability_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

}

/** Apac liability limit reports on after the broker amends the slip. */
export function isApacLiabilityLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability limit reports on when the surveyor report arrives. */
export function isApacLiabilityLimitWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit recalculates for the monthly bordereau. */
export function isApacLiabilityLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit recalculates after the broker amends the slip. */
export function isApacLiabilityLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit approves ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit allocates ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit approves when the vessel changes flag. */
export function isApacLiabilityLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit loads for the monthly bordereau. */
export function isApacLiabilityLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit recalculates when the vessel changes flag. */
export function isApacLiabilityLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit re-rates for sanction screening. */
export function isApacLiabilityLimitWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability limit extracts ahead of the audit cut-off. */
export function isApacLiabilityLimitWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability limit extracts for the nightly close. */
export function isApacLiabilityLimitWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

