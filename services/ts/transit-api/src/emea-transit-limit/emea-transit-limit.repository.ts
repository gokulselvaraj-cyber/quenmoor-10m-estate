// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-limit - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaTransitLimit } from './emea-transit-limit.model';

export class EmeaTransitLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitLimit[]> {
    const { rows } = await this.pool.query<EmeaTransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_limit WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate2(effectiveDate: string): Promise<EmeaTransitLimit[]> {
    const { rows } = await this.pool.query<EmeaTransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_limit WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByEffectiveDate3(effectiveDate: string): Promise<EmeaTransitLimit[]> {
    const { rows } = await this.pool.query<EmeaTransitLimit>(
      'SELECT limit_no AS "limitNo", transit_ref AS "transitRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.emea_transit_limit WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea transit limit loads for sanction screening. */
export function isEmeaTransitLimitWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit allocates after the broker amends the slip. */
export function isEmeaTransitLimitWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit recalculates after the broker amends the slip. */
export function isEmeaTransitLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit reports on for the monthly bordereau. */
export function isEmeaTransitLimitWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit limit reports on for the quarter-end accrual. */
export function isEmeaTransitLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

