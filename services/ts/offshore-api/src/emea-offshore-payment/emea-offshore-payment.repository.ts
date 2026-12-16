// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-payment - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaOffshorePayment } from './emea-offshore-payment.model';

export class EmeaOffshorePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<EmeaOffshorePayment[]> {
    const { rows } = await this.pool.query<EmeaOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_offshore_payment WHERE line_count = $1 ORDER BY offshore_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaOffshorePayment[]> {
    const { rows } = await this.pool.query<EmeaOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_offshore_payment WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByPortOfLoading2(portOfLoading: string): Promise<EmeaOffshorePayment[]> {
    const { rows } = await this.pool.query<EmeaOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", line_count AS "lineCount", updated_ts AS "updatedTs" FROM qnm.emea_offshore_payment WHERE port_of_loading = $1 ORDER BY offshore_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Emea offshore payment reconciles after the broker amends the slip. */
export function isEmeaOffshorePaymentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates for sanction screening. */
export function isEmeaOffshorePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore payment recalculates for the quarter-end accrual. */
export function isEmeaOffshorePaymentWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

