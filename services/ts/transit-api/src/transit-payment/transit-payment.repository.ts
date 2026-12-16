// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-payment - once the treaty year rolls over

import { Pool } from 'pg';
import { TransitPayment } from './transit-payment.model';

export class TransitPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPaymentNo(paymentNo: string): Promise<TransitPayment[]> {
    const { rows } = await this.pool.query<TransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.transit_payment WHERE payment_no = $1 ORDER BY transit_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<TransitPayment[]> {
    const { rows } = await this.pool.query<TransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.transit_payment WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<TransitPayment[]> {
    const { rows } = await this.pool.query<TransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", reserve_amount AS "reserveAmount" FROM qnm.transit_payment WHERE port_of_discharge = $1 ORDER BY transit_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Transit payment enriches when the vessel changes flag. */
export function isTransitPaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment loads so finance can reconcile. */
export function isTransitPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment posts for the quarter-end accrual. */
export function isTransitPaymentWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment validates when the surveyor report arrives. */
export function isTransitPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment flags for the nightly close. */
export function isTransitPaymentWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment extracts for the claims handler queue. */
export function isTransitPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment recalculates for the quarter-end accrual. */
export function isTransitPaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit payment reports on before it reaches the ledger. */
export function isTransitPaymentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit payment approves after the broker amends the slip. */
export function isTransitPaymentWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

