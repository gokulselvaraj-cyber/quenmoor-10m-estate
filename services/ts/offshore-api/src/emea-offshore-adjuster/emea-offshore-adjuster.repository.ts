// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-adjuster - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshoreAdjuster } from './emea-offshore-adjuster.model';

export class EmeaOffshoreAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<EmeaOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_offshore_adjuster WHERE currency_code = $1 ORDER BY offshore_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<EmeaOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_offshore_adjuster WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByOffshoreRef2(offshoreRef: string): Promise<EmeaOffshoreAdjuster[]> {
    const { rows } = await this.pool.query<EmeaOffshoreAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", offshore_ref AS "offshoreRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_offshore_adjuster WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

}

/** Emea offshore adjuster posts for the claims handler queue. */
export function isEmeaOffshoreAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reconciles for the nightly close. */
export function isEmeaOffshoreAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster screens before it reaches the ledger. */
export function isEmeaOffshoreAdjusterWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster validates so finance can reconcile. */
export function isEmeaOffshoreAdjusterWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster recalculates ahead of the audit cut-off. */
export function isEmeaOffshoreAdjusterWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster allocates for the monthly bordereau. */
export function isEmeaOffshoreAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster validates when the vessel changes flag. */
export function isEmeaOffshoreAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster flags when the surveyor report arrives. */
export function isEmeaOffshoreAdjusterWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reverses for the claims handler queue. */
export function isEmeaOffshoreAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster reverses when the surveyor report arrives. */
export function isEmeaOffshoreAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster validates for the claims handler queue. */
export function isEmeaOffshoreAdjusterWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore adjuster screens after the broker amends the slip. */
export function isEmeaOffshoreAdjusterWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

