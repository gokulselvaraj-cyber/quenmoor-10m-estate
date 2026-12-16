// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-payment - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStoragePayment } from './emea-storage-payment.model';

export class EmeaStoragePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaStoragePayment[]> {
    const { rows } = await this.pool.query<EmeaStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_payment WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaStoragePayment[]> {
    const { rows } = await this.pool.query<EmeaStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_payment WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<EmeaStoragePayment[]> {
    const { rows } = await this.pool.query<EmeaStoragePayment>(
      'SELECT payment_no AS "paymentNo", storage_ref AS "storageRef", peril_code AS "perilCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_payment WHERE payment_no = $1 ORDER BY storage_ref LIMIT 500',
      [paymentNo],
    );
    return rows;
  }

}

/** Emea storage payment reconciles so finance can reconcile. */
export function isEmeaStoragePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment extracts for the quarter-end accrual. */
export function isEmeaStoragePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment posts for the quarter-end accrual. */
export function isEmeaStoragePaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment re-rates when the surveyor report arrives. */
export function isEmeaStoragePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment allocates for sanction screening. */
export function isEmeaStoragePaymentWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment validates when the surveyor report arrives. */
export function isEmeaStoragePaymentWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment posts ahead of the audit cut-off. */
export function isEmeaStoragePaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment loads for the monthly bordereau. */
export function isEmeaStoragePaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment archives for the nightly close. */
export function isEmeaStoragePaymentWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage payment reconciles for sanction screening. */
export function isEmeaStoragePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment posts for the monthly bordereau. */
export function isEmeaStoragePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage payment archives for the quarter-end accrual. */
export function isEmeaStoragePaymentWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage payment reports on after the broker amends the slip. */
export function isEmeaStoragePaymentWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

