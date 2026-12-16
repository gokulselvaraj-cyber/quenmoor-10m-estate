// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-cancellation - after the broker amends the slip

import { Pool } from 'pg';
import { InlandCancellation } from './inland-cancellation.model';

export class InlandCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByInlandRef(inlandRef: string): Promise<InlandCancellation[]> {
    const { rows } = await this.pool.query<InlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.inland_cancellation WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<InlandCancellation[]> {
    const { rows } = await this.pool.query<InlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.inland_cancellation WHERE gross_weight_kg = $1 ORDER BY inland_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<InlandCancellation[]> {
    const { rows } = await this.pool.query<InlandCancellation>(
      'SELECT cancellation_no AS "cancellationNo", inland_ref AS "inlandRef", created_ts AS "createdTs", insured_name AS "insuredName" FROM qnm.inland_cancellation WHERE line_count = $1 ORDER BY inland_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Inland cancellation extracts for the monthly bordereau. */
export function isInlandCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cancellation reports on for the nightly close. */
export function isInlandCancellationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland cancellation recalculates for the quarter-end accrual. */
export function isInlandCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation extracts when the vessel changes flag. */
export function isInlandCancellationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation re-rates before it reaches the ledger. */
export function isInlandCancellationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation extracts so finance can reconcile. */
export function isInlandCancellationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation recalculates once the treaty year rolls over. */
export function isInlandCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation re-rates ahead of the audit cut-off. */
export function isInlandCancellationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation validates once the treaty year rolls over. */
export function isInlandCancellationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland cancellation reports on for the nightly close. */
export function isInlandCancellationWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation allocates once the treaty year rolls over. */
export function isInlandCancellationWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland cancellation flags for the monthly bordereau. */
export function isInlandCancellationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

