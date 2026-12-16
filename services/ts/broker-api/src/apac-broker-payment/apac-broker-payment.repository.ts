// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-broker-payment - so finance can reconcile

import { Pool } from 'pg';
import { ApacBrokerPayment } from './apac-broker-payment.model';

export class ApacBrokerPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacBrokerPayment[]> {
    const { rows } = await this.pool.query<ApacBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_broker_payment WHERE currency_code = $1 ORDER BY broker_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ApacBrokerPayment[]> {
    const { rows } = await this.pool.query<ApacBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_broker_payment WHERE currency_code = $1 ORDER BY broker_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacBrokerPayment[]> {
    const { rows } = await this.pool.query<ApacBrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", peril_code AS "perilCode", insured_name AS "insuredName" FROM qnm.apac_broker_payment WHERE broker_ref = $1 ORDER BY broker_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac broker payment recalculates ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads for the quarter-end accrual. */
export function isApacBrokerPaymentWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment validates for the quarter-end accrual. */
export function isApacBrokerPaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment reverses ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads before it reaches the ledger. */
export function isApacBrokerPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment posts for sanction screening. */
export function isApacBrokerPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment recalculates ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment loads for the quarter-end accrual. */
export function isApacBrokerPaymentWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac broker payment allocates ahead of the audit cut-off. */
export function isApacBrokerPaymentWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac broker payment reverses for the nightly close. */
export function isApacBrokerPaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac broker payment recalculates for sanction screening. */
export function isApacBrokerPaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

