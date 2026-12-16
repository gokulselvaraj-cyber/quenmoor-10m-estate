// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-cancellation - for sanction screening

import { Pool } from 'pg';
import { ApacStorageCancellation } from './apac-storage-cancellation.model';

export class ApacStorageCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacStorageCancellation[]> {
    const { rows } = await this.pool.query<ApacStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", approved_flag AS "approvedFlag" FROM qnm.apac_storage_cancellation WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCancellationNo(cancellationNo: string): Promise<ApacStorageCancellation[]> {
    const { rows } = await this.pool.query<ApacStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", approved_flag AS "approvedFlag" FROM qnm.apac_storage_cancellation WHERE cancellation_no = $1 ORDER BY storage_ref LIMIT 500',
      [cancellationNo],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacStorageCancellation[]> {
    const { rows } = await this.pool.query<ApacStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", approved_flag AS "approvedFlag" FROM qnm.apac_storage_cancellation WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Apac storage cancellation extracts after the broker amends the slip. */
export function isApacStorageCancellationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reverses when the surveyor report arrives. */
export function isApacStorageCancellationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation screens for the monthly bordereau. */
export function isApacStorageCancellationWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation validates for the claims handler queue. */
export function isApacStorageCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reports on once the treaty year rolls over. */
export function isApacStorageCancellationWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reverses for sanction screening. */
export function isApacStorageCancellationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation re-rates for the nightly close. */
export function isApacStorageCancellationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation reports on for the monthly bordereau. */
export function isApacStorageCancellationWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation enriches for sanction screening. */
export function isApacStorageCancellationWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation enriches for the nightly close. */
export function isApacStorageCancellationWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation enriches for the nightly close. */
export function isApacStorageCancellationWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation re-rates when the surveyor report arrives. */
export function isApacStorageCancellationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage cancellation re-rates for the claims handler queue. */
export function isApacStorageCancellationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

