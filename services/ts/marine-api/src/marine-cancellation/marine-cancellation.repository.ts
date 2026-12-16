// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-cancellation - for the nightly close

import { Pool } from 'pg';
import { MarineCancellation } from './marine-cancellation.model';

export class MarineCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<MarineCancellation[]> {
    const { rows } = await this.pool.query<MarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.marine_cancellation WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<MarineCancellation[]> {
    const { rows } = await this.pool.query<MarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.marine_cancellation WHERE approved_flag = $1 ORDER BY marine_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<MarineCancellation[]> {
    const { rows } = await this.pool.query<MarineCancellation>(
      'SELECT cancellation_no AS "cancellationNo", marine_ref AS "marineRef", insured_name AS "insuredName", approved_flag AS "approvedFlag" FROM qnm.marine_cancellation WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Marine cancellation screens for the quarter-end accrual. */
export function isMarineCancellationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation reconciles for the nightly close. */
export function isMarineCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation enriches once the treaty year rolls over. */
export function isMarineCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation recalculates for the monthly bordereau. */
export function isMarineCancellationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation allocates for the claims handler queue. */
export function isMarineCancellationWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine cancellation re-rates for the nightly close. */
export function isMarineCancellationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine cancellation extracts for the quarter-end accrual. */
export function isMarineCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

