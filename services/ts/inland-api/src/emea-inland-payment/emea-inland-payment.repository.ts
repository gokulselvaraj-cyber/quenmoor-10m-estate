// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-payment - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaInlandPayment } from './emea-inland-payment.model';

export class EmeaInlandPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaInlandPayment[]> {
    const { rows } = await this.pool.query<EmeaInlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_inland_payment WHERE status_code = $1 ORDER BY inland_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<EmeaInlandPayment[]> {
    const { rows } = await this.pool.query<EmeaInlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_inland_payment WHERE payment_no = $1 ORDER BY inland_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaInlandPayment[]> {
    const { rows } = await this.pool.query<EmeaInlandPayment>(
      'SELECT payment_no AS "paymentNo", inland_ref AS "inlandRef", rate_pct AS "ratePct", expiry_date AS "expiryDate" FROM qnm.emea_inland_payment WHERE remarks = $1 ORDER BY inland_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea inland payment enriches so finance can reconcile. */
export function isEmeaInlandPaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment recalculates for the nightly close. */
export function isEmeaInlandPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment screens after the broker amends the slip. */
export function isEmeaInlandPaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment loads for the quarter-end accrual. */
export function isEmeaInlandPaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment approves so finance can reconcile. */
export function isEmeaInlandPaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment extracts ahead of the audit cut-off. */
export function isEmeaInlandPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland payment reports on for the quarter-end accrual. */
export function isEmeaInlandPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment reverses so finance can reconcile. */
export function isEmeaInlandPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland payment screens for the quarter-end accrual. */
export function isEmeaInlandPaymentWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland payment reverses ahead of the audit cut-off. */
export function isEmeaInlandPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

