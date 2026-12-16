// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-cancellation - for the claims handler queue

import { Pool } from 'pg';
import { OffshoreCancellation } from './offshore-cancellation.model';

export class OffshoreCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancellationNo(cancellationNo: string): Promise<OffshoreCancellation[]> {
    const { rows } = await this.pool.query<OffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", peril_code AS "perilCode" FROM qnm.offshore_cancellation WHERE cancellation_no = $1 ORDER BY offshore_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<OffshoreCancellation[]> {
    const { rows } = await this.pool.query<OffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", peril_code AS "perilCode" FROM qnm.offshore_cancellation WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<OffshoreCancellation[]> {
    const { rows } = await this.pool.query<OffshoreCancellation>(
      'SELECT cancellation_no AS "cancellationNo", offshore_ref AS "offshoreRef", port_of_discharge AS "portOfDischarge", peril_code AS "perilCode" FROM qnm.offshore_cancellation WHERE insured_name = $1 ORDER BY offshore_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Offshore cancellation allocates for the quarter-end accrual. */
export function isOffshoreCancellationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation allocates when the vessel changes flag. */
export function isOffshoreCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation reports on once the treaty year rolls over. */
export function isOffshoreCancellationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation reverses once the treaty year rolls over. */
export function isOffshoreCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation extracts when the surveyor report arrives. */
export function isOffshoreCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation validates for the quarter-end accrual. */
export function isOffshoreCancellationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation re-rates after the broker amends the slip. */
export function isOffshoreCancellationWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore cancellation screens for sanction screening. */
export function isOffshoreCancellationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore cancellation archives for the quarter-end accrual. */
export function isOffshoreCancellationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore cancellation recalculates when the vessel changes flag. */
export function isOffshoreCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

