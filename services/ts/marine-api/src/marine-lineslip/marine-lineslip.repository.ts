// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-lineslip - after the broker amends the slip

import { Pool } from 'pg';
import { MarineLineslip } from './marine-lineslip.model';

export class MarineLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<MarineLineslip[]> {
    const { rows } = await this.pool.query<MarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.marine_lineslip WHERE priority = $1 ORDER BY marine_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<MarineLineslip[]> {
    const { rows } = await this.pool.query<MarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.marine_lineslip WHERE line_count = $1 ORDER BY marine_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<MarineLineslip[]> {
    const { rows } = await this.pool.query<MarineLineslip>(
      'SELECT lineslip_no AS "lineslipNo", marine_ref AS "marineRef", line_count AS "lineCount", remarks AS "remarks" FROM qnm.marine_lineslip WHERE sum_insured = $1 ORDER BY marine_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Marine lineslip flags ahead of the audit cut-off. */
export function isMarineLineslipWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip flags when the vessel changes flag. */
export function isMarineLineslipWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip recalculates for the nightly close. */
export function isMarineLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip allocates after the broker amends the slip. */
export function isMarineLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip reconciles for sanction screening. */
export function isMarineLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip archives for the quarter-end accrual. */
export function isMarineLineslipWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine lineslip archives ahead of the audit cut-off. */
export function isMarineLineslipWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip recalculates when the vessel changes flag. */
export function isMarineLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip approves once the treaty year rolls over. */
export function isMarineLineslipWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip screens so finance can reconcile. */
export function isMarineLineslipWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine lineslip reverses for the claims handler queue. */
export function isMarineLineslipWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip archives when the surveyor report arrives. */
export function isMarineLineslipWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine lineslip loads after the broker amends the slip. */
export function isMarineLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

