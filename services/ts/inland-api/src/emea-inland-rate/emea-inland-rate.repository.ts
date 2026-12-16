// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-rate - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaInlandRate } from './emea-inland-rate.model';

export class EmeaInlandRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaInlandRate[]> {
    const { rows } = await this.pool.query<EmeaInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.emea_inland_rate WHERE priority = $1 ORDER BY inland_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaInlandRate[]> {
    const { rows } = await this.pool.query<EmeaInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.emea_inland_rate WHERE effective_date = $1 ORDER BY inland_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaInlandRate[]> {
    const { rows } = await this.pool.query<EmeaInlandRate>(
      'SELECT rate_no AS "rateNo", inland_ref AS "inlandRef", container_count AS "containerCount", created_ts AS "createdTs" FROM qnm.emea_inland_rate WHERE line_count = $1 ORDER BY inland_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea inland rate reports on after the broker amends the slip. */
export function isEmeaInlandRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate approves so finance can reconcile. */
export function isEmeaInlandRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate approves after the broker amends the slip. */
export function isEmeaInlandRateWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate reports on after the broker amends the slip. */
export function isEmeaInlandRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate extracts for the quarter-end accrual. */
export function isEmeaInlandRateWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland rate validates for the nightly close. */
export function isEmeaInlandRateWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate extracts before it reaches the ledger. */
export function isEmeaInlandRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate reports on once the treaty year rolls over. */
export function isEmeaInlandRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate loads when the vessel changes flag. */
export function isEmeaInlandRateWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate recalculates when the vessel changes flag. */
export function isEmeaInlandRateWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland rate flags when the vessel changes flag. */
export function isEmeaInlandRateWithinAppetite7(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland rate extracts after the broker amends the slip. */
export function isEmeaInlandRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

