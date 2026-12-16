// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-payment - for the monthly bordereau

import { Pool } from 'pg';
import { ReinsurancePayment } from './reinsurance-payment.model';

export class ReinsurancePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ReinsurancePayment[]> {
    const { rows } = await this.pool.query<ReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_payment WHERE expiry_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<ReinsurancePayment[]> {
    const { rows } = await this.pool.query<ReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_payment WHERE reserve_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ReinsurancePayment[]> {
    const { rows } = await this.pool.query<ReinsurancePayment>(
      'SELECT payment_no AS "paymentNo", reinsurance_ref AS "reinsuranceRef", peril_code AS "perilCode", reserve_amount AS "reserveAmount" FROM qnm.reinsurance_payment WHERE deductible_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Reinsurance payment archives for the monthly bordereau. */
export function isReinsurancePaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment archives before it reaches the ledger. */
export function isReinsurancePaymentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment validates for the nightly close. */
export function isReinsurancePaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment screens so finance can reconcile. */
export function isReinsurancePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance payment reports on after the broker amends the slip. */
export function isReinsurancePaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance payment validates after the broker amends the slip. */
export function isReinsurancePaymentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance payment flags for sanction screening. */
export function isReinsurancePaymentWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

