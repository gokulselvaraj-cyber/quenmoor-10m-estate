// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// broker-payment - for the claims handler queue

import { Pool } from 'pg';
import { BrokerPayment } from './broker-payment.model';

export class BrokerPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<BrokerPayment[]> {
    const { rows } = await this.pool.query<BrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", quantity AS "quantity" FROM qnm.broker_payment WHERE insured_name = $1 ORDER BY broker_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<BrokerPayment[]> {
    const { rows } = await this.pool.query<BrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", quantity AS "quantity" FROM qnm.broker_payment WHERE payment_no = $1 ORDER BY broker_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<BrokerPayment[]> {
    const { rows } = await this.pool.query<BrokerPayment>(
      'SELECT payment_no AS "paymentNo", broker_ref AS "brokerRef", port_of_loading AS "portOfLoading", quantity AS "quantity" FROM qnm.broker_payment WHERE effective_date = $1 ORDER BY broker_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Broker payment allocates when the surveyor report arrives. */
export function isBrokerPaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment reverses for sanction screening. */
export function isBrokerPaymentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker payment validates for the quarter-end accrual. */
export function isBrokerPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment reconciles so finance can reconcile. */
export function isBrokerPaymentWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment loads for sanction screening. */
export function isBrokerPaymentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Broker payment approves when the surveyor report arrives. */
export function isBrokerPaymentWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Broker payment reconciles when the surveyor report arrives. */
export function isBrokerPaymentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Broker payment flags ahead of the audit cut-off. */
export function isBrokerPaymentWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

