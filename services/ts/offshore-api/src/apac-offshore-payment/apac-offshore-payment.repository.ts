// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-payment - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacOffshorePayment } from './apac-offshore-payment.model';

export class ApacOffshorePaymentRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<ApacOffshorePayment[]> {
    const { rows } = await this.pool.query<ApacOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_payment WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [offshoreRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacOffshorePayment[]> {
    const { rows } = await this.pool.query<ApacOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_payment WHERE vessel_name = $1 ORDER BY offshore_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByPaymentNo(paymentNo: string): Promise<ApacOffshorePayment[]> {
    const { rows } = await this.pool.query<ApacOffshorePayment>(
      'SELECT payment_no AS "paymentNo", offshore_ref AS "offshoreRef", net_amount AS "netAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_offshore_payment WHERE payment_no = $1 ORDER BY offshore_ref LIMIT 500',
      [paymentNo],
    );
    return rows;
  }

}

/** Apac offshore payment re-rates for the claims handler queue. */
export function isApacOffshorePaymentWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates for the monthly bordereau. */
export function isApacOffshorePaymentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reverses after the broker amends the slip. */
export function isApacOffshorePaymentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment flags so finance can reconcile. */
export function isApacOffshorePaymentWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment loads after the broker amends the slip. */
export function isApacOffshorePaymentWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reconciles for the monthly bordereau. */
export function isApacOffshorePaymentWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment archives when the surveyor report arrives. */
export function isApacOffshorePaymentWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment recalculates for the claims handler queue. */
export function isApacOffshorePaymentWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment validates when the vessel changes flag. */
export function isApacOffshorePaymentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reverses for the monthly bordereau. */
export function isApacOffshorePaymentWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reconciles when the vessel changes flag. */
export function isApacOffshorePaymentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore payment reconciles for the quarter-end accrual. */
export function isApacOffshorePaymentWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

