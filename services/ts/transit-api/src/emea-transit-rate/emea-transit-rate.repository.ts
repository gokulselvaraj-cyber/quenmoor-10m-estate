// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-rate - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitRate } from './emea-transit-rate.model';

export class EmeaTransitRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaTransitRate[]> {
    const { rows } = await this.pool.query<EmeaTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_rate WHERE created_ts = $1 ORDER BY transit_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<EmeaTransitRate[]> {
    const { rows } = await this.pool.query<EmeaTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_rate WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitRate[]> {
    const { rows } = await this.pool.query<EmeaTransitRate>(
      'SELECT rate_no AS "rateNo", transit_ref AS "transitRef", cancelled_flag AS "cancelledFlag", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_transit_rate WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea transit rate flags ahead of the audit cut-off. */
export function isEmeaTransitRateWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate extracts after the broker amends the slip. */
export function isEmeaTransitRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate reports on for the claims handler queue. */
export function isEmeaTransitRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit rate recalculates for the quarter-end accrual. */
export function isEmeaTransitRateWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit rate recalculates once the treaty year rolls over. */
export function isEmeaTransitRateWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate extracts for the nightly close. */
export function isEmeaTransitRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit rate validates once the treaty year rolls over. */
export function isEmeaTransitRateWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit rate extracts ahead of the audit cut-off. */
export function isEmeaTransitRateWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

