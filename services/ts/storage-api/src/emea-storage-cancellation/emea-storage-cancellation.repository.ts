// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-cancellation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaStorageCancellation } from './emea-storage-cancellation.model';

export class EmeaStorageCancellationRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStorageCancellation[]> {
    const { rows } = await this.pool.query<EmeaStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.emea_storage_cancellation WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaStorageCancellation[]> {
    const { rows } = await this.pool.query<EmeaStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.emea_storage_cancellation WHERE contact_email = $1 ORDER BY storage_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByStatusCode2(statusCode: string): Promise<EmeaStorageCancellation[]> {
    const { rows } = await this.pool.query<EmeaStorageCancellation>(
      'SELECT cancellation_no AS "cancellationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", created_by AS "createdBy" FROM qnm.emea_storage_cancellation WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Emea storage cancellation reverses for the nightly close. */
export function isEmeaStorageCancellationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation extracts when the vessel changes flag. */
export function isEmeaStorageCancellationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation allocates once the treaty year rolls over. */
export function isEmeaStorageCancellationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation screens for the monthly bordereau. */
export function isEmeaStorageCancellationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage cancellation archives once the treaty year rolls over. */
export function isEmeaStorageCancellationWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

