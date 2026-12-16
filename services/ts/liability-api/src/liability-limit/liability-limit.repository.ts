// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-limit - ahead of the audit cut-off

import { Pool } from 'pg';
import { LiabilityLimit } from './liability-limit.model';

export class LiabilityLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<LiabilityLimit[]> {
    const { rows } = await this.pool.query<LiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.liability_limit WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<LiabilityLimit[]> {
    const { rows } = await this.pool.query<LiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.liability_limit WHERE container_count = $1 ORDER BY liability_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<LiabilityLimit[]> {
    const { rows } = await this.pool.query<LiabilityLimit>(
      'SELECT limit_no AS "limitNo", liability_ref AS "liabilityRef", cargo_class AS "cargoClass", country_code AS "countryCode" FROM qnm.liability_limit WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Liability limit reverses once the treaty year rolls over. */
export function isLiabilityLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability limit reports on for the quarter-end accrual. */
export function isLiabilityLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability limit allocates for the claims handler queue. */
export function isLiabilityLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability limit allocates for sanction screening. */
export function isLiabilityLimitWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability limit archives when the surveyor report arrives. */
export function isLiabilityLimitWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability limit enriches after the broker amends the slip. */
export function isLiabilityLimitWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

