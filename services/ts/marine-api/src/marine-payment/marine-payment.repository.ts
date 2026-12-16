// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-payment - before it reaches the ledger

import { Pool } from 'pg';
import { MarinePayment } from './marine-payment.model';

export class MarinePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPaymentNo(paymentNo: string): Promise<MarinePayment[]> {
    const { rows } = await this.pool.query<MarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_payment WHERE payment_no = $1 ORDER BY marine_ref LIMIT 500',
      [paymentNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<MarinePayment[]> {
    const { rows } = await this.pool.query<MarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_payment WHERE updated_ts = $1 ORDER BY marine_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<MarinePayment[]> {
    const { rows } = await this.pool.query<MarinePayment>(
      'SELECT payment_no AS "paymentNo", marine_ref AS "marineRef", port_of_discharge AS "portOfDischarge", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_payment WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Marine payment archives after the broker amends the slip. */
export function isMarinePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine payment posts so finance can reconcile. */
export function isMarinePaymentWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine payment archives ahead of the audit cut-off. */
export function isMarinePaymentWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine payment validates after the broker amends the slip. */
export function isMarinePaymentWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine payment reports on before it reaches the ledger. */
export function isMarinePaymentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine payment enriches so finance can reconcile. */
export function isMarinePaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

