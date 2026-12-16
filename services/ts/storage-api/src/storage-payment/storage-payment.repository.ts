// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-payment - ahead of the audit cut-off

import { Pool } from 'pg';
import { StoragePayment } from './storage-payment.model';

export class StoragePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<StoragePayment[]> {
    const { rows } = await this.pool.query<StoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.storage_payment WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StoragePayment[]> {
    const { rows } = await this.pool.query<StoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.storage_payment WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<StoragePayment[]> {
    const { rows } = await this.pool.query<StoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", voyage_ref AS "voyageRef", created_ts AS "createdTs" FROM qnm.storage_payment WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Storage payment enriches for the nightly close. */
export function isStoragePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment archives after the broker amends the slip. */
export function isStoragePaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment extracts for the claims handler queue. */
export function isStoragePaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment reports on when the surveyor report arrives. */
export function isStoragePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment enriches after the broker amends the slip. */
export function isStoragePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage payment re-rates so finance can reconcile. */
export function isStoragePaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage payment extracts after the broker amends the slip. */
export function isStoragePaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

