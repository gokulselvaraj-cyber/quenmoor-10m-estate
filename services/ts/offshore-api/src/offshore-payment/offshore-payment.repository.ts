// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-payment - for the quarter-end accrual

import { Pool } from 'pg';
import { OffshorePayment } from './offshore-payment.model';

export class OffshorePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<OffshorePayment[]> {
    const { rows } = await this.pool.query<OffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_payment WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<OffshorePayment[]> {
    const { rows } = await this.pool.query<OffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_payment WHERE voyage_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<OffshorePayment[]> {
    const { rows } = await this.pool.query<OffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", line_count AS "lineCount" FROM qnm.offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 100',
      [paymentNo],
    );
    return rows;
  }

}

/** Offshore payment allocates so finance can reconcile. */
export function isOffshorePaymentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment screens for the nightly close. */
export function isOffshorePaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment screens ahead of the audit cut-off. */
export function isOffshorePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment archives after the broker amends the slip. */
export function isOffshorePaymentWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore payment re-rates when the surveyor report arrives. */
export function isOffshorePaymentWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore payment reports on once the treaty year rolls over. */
export function isOffshorePaymentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore payment flags for the claims handler queue. */
export function isOffshorePaymentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore payment validates for sanction screening. */
export function isOffshorePaymentWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment enriches ahead of the audit cut-off. */
export function isOffshorePaymentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore payment screens after the broker amends the slip. */
export function isOffshorePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

