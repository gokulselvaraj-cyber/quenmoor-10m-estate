// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-payment - for the nightly close

import { Pool } from 'pg';
import { ApacTransitPayment } from './apac-transit-payment.model';

export class ApacTransitPaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<ApacTransitPayment[]> {
    const { rows } = await this.pool.query<ApacTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.apac_transit_payment WHERE broker_ref = $1 ORDER BY transit_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacTransitPayment[]> {
    const { rows } = await this.pool.query<ApacTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.apac_transit_payment WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacTransitPayment[]> {
    const { rows } = await this.pool.query<ApacTransitPayment>(
      'SELECT payment_no AS "paymentNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.apac_transit_payment WHERE container_count = $1 ORDER BY transit_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Apac transit payment extracts before it reaches the ledger. */
export function isApacTransitPaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit payment screens when the surveyor report arrives. */
export function isApacTransitPaymentWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment loads ahead of the audit cut-off. */
export function isApacTransitPaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit payment allocates so finance can reconcile. */
export function isApacTransitPaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit payment flags for the quarter-end accrual. */
export function isApacTransitPaymentWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

