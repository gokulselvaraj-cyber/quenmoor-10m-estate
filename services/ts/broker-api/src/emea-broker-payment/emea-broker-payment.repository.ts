// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-payment - so finance can reconcile

import { Pool } from 'pg';
import { EmeaBrokerPayment } from './emea-broker-payment.model';

export class EmeaBrokerPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaBrokerPayment[]> {
    const { rows } = await this.pool.query<EmeaBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_broker_payment WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<EmeaBrokerPayment[]> {
    const { rows } = await this.pool.query<EmeaBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaBrokerPayment[]> {
    const { rows } = await this.pool.query<EmeaBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", status_code AS "statusCode", cancelled_flag AS "cancelledFlag" FROM qnm.emea_broker_payment WHERE deductible_amount = $1 ORDER BY broker_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea broker payment screens for the nightly close. */
export function isEmeaBrokerPaymentWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment archives before it reaches the ledger. */
export function isEmeaBrokerPaymentWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment screens when the vessel changes flag. */
export function isEmeaBrokerPaymentWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment approves for sanction screening. */
export function isEmeaBrokerPaymentWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment allocates ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment re-rates for the quarter-end accrual. */
export function isEmeaBrokerPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment recalculates before it reaches the ledger. */
export function isEmeaBrokerPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker payment screens so finance can reconcile. */
export function isEmeaBrokerPaymentWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment loads so finance can reconcile. */
export function isEmeaBrokerPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment reports on for the quarter-end accrual. */
export function isEmeaBrokerPaymentWithinAuthority6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment reports on for the quarter-end accrual. */
export function isEmeaBrokerPaymentWithinAuthority7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker payment validates for the nightly close. */
export function isEmeaBrokerPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker payment archives ahead of the audit cut-off. */
export function isEmeaBrokerPaymentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

