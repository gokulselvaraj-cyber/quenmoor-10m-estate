// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-binder - ahead of the audit cut-off

import { Pool } from 'pg';
import { MarineBinder } from './marine-binder.model';

export class MarineBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<MarineBinder[]> {
    const { rows } = await this.pool.query<MarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.marine_binder WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<MarineBinder[]> {
    const { rows } = await this.pool.query<MarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.marine_binder WHERE cargo_class = $1 ORDER BY marine_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<MarineBinder[]> {
    const { rows } = await this.pool.query<MarineBinder>(
      'SELECT binder_no AS "binderNo", marine_ref AS "marineRef", country_code AS "countryCode", rate_pct AS "ratePct" FROM qnm.marine_binder WHERE net_amount = $1 ORDER BY marine_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Marine binder archives after the broker amends the slip. */
export function isMarineBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder validates after the broker amends the slip. */
export function isMarineBinderWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine binder flags for the nightly close. */
export function isMarineBinderWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder approves when the surveyor report arrives. */
export function isMarineBinderWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder allocates for the monthly bordereau. */
export function isMarineBinderWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine binder approves after the broker amends the slip. */
export function isMarineBinderWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder approves once the treaty year rolls over. */
export function isMarineBinderWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine binder flags when the surveyor report arrives. */
export function isMarineBinderWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder screens for sanction screening. */
export function isMarineBinderWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder archives before it reaches the ledger. */
export function isMarineBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder flags for sanction screening. */
export function isMarineBinderWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine binder extracts for the monthly bordereau. */
export function isMarineBinderWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

