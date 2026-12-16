// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-payment - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacStoragePayment } from './apac-storage-payment.model';

export class ApacStoragePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacStoragePayment[]> {
    const { rows } = await this.pool.query<ApacStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", contact_email AS "contactEmail", cargo_class AS "cargoClass" FROM qnm.apac_storage_payment WHERE priority = $1 ORDER BY storage_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<ApacStoragePayment[]> {
    const { rows } = await this.pool.query<ApacStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", contact_email AS "contactEmail", cargo_class AS "cargoClass" FROM qnm.apac_storage_payment WHERE payment_no = $1 ORDER BY storage_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStoragePayment[]> {
    const { rows } = await this.pool.query<ApacStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", contact_email AS "contactEmail", cargo_class AS "cargoClass" FROM qnm.apac_storage_payment WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Apac storage payment posts when the surveyor report arrives. */
export function isApacStoragePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage payment loads for the quarter-end accrual. */
export function isApacStoragePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

